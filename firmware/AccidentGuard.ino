/*
  AccidentGuard — ESP32 Final Code
  ─────────────────────────────────
  Sensors : MPU6050, DHT22, MAX4466, GPS, Seatbelt
  Wireless: ESP32 WiFi WebSocket (no Python needed!)
  
  LIBRARIES NEEDED (install via Arduino Library Manager):
    - TinyGPSPlus       by Mikal Hart
    - DHT sensor library by Adafruit
    - ArduinoJson        by Benoit Blanchon
    - WebSockets         by Markus Sattler  ← for wireless
    - WiFi               (built-in ESP32)
*/

#include <Wire.h>
#include <TinyGPS++.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <WebSocketsServer.h>

// ─── WIFI CONFIG ─────────────────────────────────────────────
// OPTION A: Connect to your home WiFi (recommended)
#define WIFI_SSID     "YOUR_WIFI_SSID"       // ← change
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"   // Set locally; do not commit real credentials
#define AP_SSID       "NextRide-ESP32"
#define AP_PASSWORD   "CHANGE_THIS_AP_PASSWORD" // At least 8 characters; set locally

// OPTION B: fallback hotspot credentials are configured above.

// ─── PIN CONFIG ───────────────────────────────────────────────
#define MPU_ADDR     0x68
#define DHTPIN       4
#define DHTTYPE      DHT22
#define MIC_PIN      34
#define SEATBELT_PIN 35    // external 10k pull-up to 3.3V; switch to GND = BUCKLED

// ─── SOUND CONFIG ─────────────────────────────────────────────
#define MIC_SAMPLES       150      // samples per sound reading
#define SOUND_THRESHOLD   600      // above this = crash sound
                                   // tune: silence~50, clap~800-2000

// ─── IMPACT CONFIG ────────────────────────────────────────────
// deltaAcc = totalAcc - 9.81 (removes gravity)
// 8.0 m/s² delta = moderate crash
// 12.0 m/s² delta = severe crash
#define IMPACT_THRESHOLD  8.0      // m/s² above gravity baseline

// ─── TIMING ───────────────────────────────────────────────────
#define LOOP_INTERVAL     500      // ms between main loop runs
#define DHT_INTERVAL      2500     // ms between DHT reads (min 2000)
#define SOUND_DEBOUNCE_MS 800      // ms between sound triggers

// ─── OBJECTS ─────────────────────────────────────────────────
DHT           dht(DHTPIN, DHTTYPE);
TinyGPSPlus   gps;
HardwareSerial GPSserial(2);
WebSocketsServer wsServer(81);    // WebSocket on port 81

// ─── STATE ───────────────────────────────────────────────────
float   lastTemp     = 0.0;
float   lastHumid    = 0.0;
bool    dhtValid     = false;
unsigned long lastDHTread    = 0;
unsigned long lastSoundEvent = 0;
unsigned long lastLoop       = 0;

// Gravity baseline — calibrated at startup
float gravityBaseline = 9.81;
bool mpuCalibrated = false;

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  // GPIO35 has no internal pull-up on ESP32-WROOM-32.\n  // Fit an external 10k pull-up to 3.3V and a dry-contact switch to GND.\n  pinMode(SEATBELT_PIN, INPUT);

  // ── MPU6050 ──────────────────────────────────────────────────
  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0);
  Wire.endTransmission(true);

  // Configure MPU: ±4g range for better crash sensitivity
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C); Wire.write(0x08);  // ACCEL_CONFIG: ±4g
  Wire.endTransmission(true);

  // Configure gyro range to ±500 degrees/second (65.5 LSB/(deg/s)).
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B); Wire.write(0x08);  // GYRO_CONFIG: ±500 dps
  Wire.endTransmission(true);

  // ── DHT22 ────────────────────────────────────────────────────
  dht.begin();

  // ── GPS ──────────────────────────────────────────────────────
  GPSserial.begin(9600, SERIAL_8N1, 16, 17);

  // ── WiFi ─────────────────────────────────────────────────────
  Serial.println("Connecting to WiFi...");

  // OPTION A: Connect to existing WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500); Serial.print("."); tries++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP Address: "); Serial.println(WiFi.localIP());
    Serial.println("Open dashboard and set WS_IP to: " + WiFi.localIP().toString());
  } else {
    // Fallback: create hotspot if WiFi fails
    Serial.println("\nWiFi failed — creating hotspot...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    Serial.print("Hotspot IP: "); Serial.println(WiFi.softAPIP());
    Serial.print("Connect phone/laptop to WiFi: "); Serial.println(AP_SSID);
    Serial.print("Password: "); Serial.println(AP_PASSWORD);
    Serial.print("Then open dashboard with IP: "); Serial.println(WiFi.softAPIP());
  }

  // ── WebSocket server ─────────────────────────────────────────
  wsServer.begin();
  wsServer.onEvent(wsEvent);
  Serial.println("WebSocket server started on port 81");

  // ── Calibrate gravity baseline ────────────────────────────────
  calibrateGravity();

  Serial.println("System ready!");
  Serial.println("──────────────────────────────────");
}

// ─────────────────────────────────────────────────────────────
void calibrateGravity() {
  Serial.println("Calibrating gravity baseline — keep device still...");
  delay(500);

  float sum = 0.0;
  const int requestedSamples = 50;
  int validSamples = 0;

  for (int i = 0; i < requestedSamples; i++) {
    int16_t ax, ay, az;
    if (readMPURaw(ax, ay, az)) {
      float axf = (ax / 8192.0) * 9.81;
      float ayf = (ay / 8192.0) * 9.81;
      float azf = (az / 8192.0) * 9.81;
      sum += sqrt(axf * axf + ayf * ayf + azf * azf);
      validSamples++;
    }
    delay(20);
  }

  if (validSamples >= 40) {
    gravityBaseline = sum / validSamples;
    mpuCalibrated = true;
    Serial.print("Gravity baseline: "); Serial.println(gravityBaseline);
  } else {
    mpuCalibrated = false;
    Serial.println("MPU6050 calibration failed: check I2C wiring/address. Impact detection disabled.");
  }
}

// ─────────────────────────────────────────────────────────────
bool readMPURaw(int16_t &ax, int16_t &ay, int16_t &az) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)6, (uint8_t)true) != 6) return false;
  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

// ─────────────────────────────────────────────────────────────
bool readMPUFull(int16_t &ax, int16_t &ay, int16_t &az,
                 int16_t &gx, int16_t &gy, int16_t &gz) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14, (uint8_t)true) != 14) return false;
  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  Wire.read(); Wire.read();
  gx = (int16_t)((Wire.read() << 8) | Wire.read());
  gy = (int16_t)((Wire.read() << 8) | Wire.read());
  gz = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

// ─────────────────────────────────────────────────────────────
// Read mic peak amplitude — simple and reliable
int readSoundAmplitude() {
  int peak = 0;
  for (int i = 0; i < MIC_SAMPLES; i++) {
    int raw = analogRead(MIC_PIN);
    int amp = abs(raw - 2048);
    if (amp > peak) peak = amp;
    delayMicroseconds(80);
  }
  return peak;
}

// ─────────────────────────────────────────────────────────────
void wsEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length) {
  if (type == WStype_CONNECTED) {
    Serial.printf("[WS] Client #%u connected\n", num);
  } else if (type == WStype_DISCONNECTED) {
    Serial.printf("[WS] Client #%u disconnected\n", num);
  }
}

// ─────────────────────────────────────────────────────────────
void loop() {
  wsServer.loop();  // handle WebSocket events

  // Rate limit main loop
  if (millis() - lastLoop < LOOP_INTERVAL) return;
  lastLoop = millis();

  // ── READ MPU ─────────────────────────────────────────────────
  int16_t ax, ay, az, gx, gy, gz;
  bool mpuSampleValid = readMPUFull(ax, ay, az, gx, gy, gz);
  float totalAcc = 0.0;
  float deltaAcc = 0.0;
  if (mpuSampleValid && mpuCalibrated) {
    float ax_ms = (ax / 8192.0) * 9.81;
    float ay_ms = (ay / 8192.0) * 9.81;
    float az_ms = (az / 8192.0) * 9.81;
    totalAcc = sqrt(ax_ms * ax_ms + ay_ms * ay_ms + az_ms * az_ms);
    deltaAcc = totalAcc - gravityBaseline;
    if (deltaAcc < 0) deltaAcc = 0;
  }

  // ── READ DHT (with caching) ───────────────────────────────────
  if (millis() - lastDHTread >= DHT_INTERVAL) {
    lastDHTread = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h) && t > -40 && t < 80 && h >= 0 && h <= 100) {
      lastTemp  = t;
      lastHumid = h;
      dhtValid  = true;
    }
  }

  // ── READ GPS ─────────────────────────────────────────────────
  while (GPSserial.available()) gps.encode(GPSserial.read());

  float speed = gps.speed.isValid()    ? gps.speed.kmph() : 0.0;
  float lat   = gps.location.isValid() ? gps.location.lat() : 0.0;
  float lng   = gps.location.isValid() ? gps.location.lng() : 0.0;\n  bool gpsFix  = gps.location.isValid() && gps.location.age() < 5000;

  // ── READ SOUND ───────────────────────────────────────────────
  int soundAmp = readSoundAmplitude();
  bool soundCrash  = (soundAmp > SOUND_THRESHOLD) &&
                     (millis() - lastSoundEvent > SOUND_DEBOUNCE_MS);
  if (soundCrash) lastSoundEvent = millis();

  // ── READ SEATBELT ────────────────────────────────────────────
  // Wire shorted to GND = LOW = BUCKLED
  bool seatbelt = (digitalRead(SEATBELT_PIN) == LOW);

  // ── IMPACT DETECTION ─────────────────────────────────────────
  bool impactCrash = mpuSampleValid && mpuCalibrated && (deltaAcc > IMPACT_THRESHOLD);

  // ── DETERMINE CRASH TYPE ─────────────────────────────────────
  String crashType = "none";
  if (soundCrash && impactCrash)  crashType = "full";
  else if (impactCrash)           crashType = "impact";
  else if (soundCrash)            crashType = "sound";

  // ── SERIAL DEBUG ─────────────────────────────────────────────
  Serial.println("------ SENSOR DATA ------");
  Serial.print("Speed       : "); Serial.print(speed);    Serial.println(" km/h");
  Serial.print("Temperature : "); Serial.print(lastTemp); Serial.println(" C");
  Serial.print("Humidity    : "); Serial.print(lastHumid);Serial.println(" %");
  Serial.print("Total Acc   : "); Serial.print(totalAcc); Serial.println(" m/s2");
  Serial.print("Delta Acc   : "); Serial.print(deltaAcc); Serial.println(" m/s2 (gravity removed)");
  Serial.print("Sound Amp   : "); Serial.println(soundAmp);
  Serial.print("Seatbelt    : "); Serial.println(seatbelt ? "BUCKLED" : "UNBUCKLED");

  // Alert output
  if (crashType == "full") {
    Serial.println(">>> ACCIDENT DETECTED <<<");
    Serial.print("GPS: https://maps.google.com/?q=");
    if (gpsFix) {\n      Serial.print(lat, 6); Serial.print(","); Serial.println(lng, 6);\n    } else {\n      Serial.println("GPS fix unavailable; location not reported.");\n    }
  } else if (crashType == "impact") {
    Serial.println(">>> HARD IMPACT DETECTED <<<");
  } else if (crashType == "sound") {
    Serial.println(">>> CRASH SOUND DETECTED <<<");
  } else {
    Serial.println("Normal Driving");
  }
  if (!seatbelt) Serial.println(">>> SEATBELT WARNING <<<");
  Serial.println("-------------------------");

  // ── SEND JSON OVER WEBSOCKET ──────────────────────────────────
  StaticJsonDocument<256> doc;
  doc["speed"]    = round(speed * 10) / 10.0;
  doc["totalAcc"] = round(deltaAcc * 100) / 100.0;  // send deltaAcc (gravity removed)
  doc["temp"]     = dhtValid ? round(lastTemp * 10) / 10.0 : 0;
  doc["humid"]    = dhtValid ? round(lastHumid * 10) / 10.0 : 0;
  doc["sound"]    = soundAmp;
  doc["lat"]      = lat;
  doc["lng"]      = lng;\n  doc["gpsValid"] = gpsFix;
  doc["seatbelt"] = seatbelt;
  doc["crash"]    = crashType;
  doc["dhtOk"]    = dhtValid;

  String json;
  serializeJson(doc, json);
  wsServer.broadcastTXT(json);
}
