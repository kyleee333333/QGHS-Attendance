/*
 QGHS CONNECT — TWO R307 SHARED ENTRANCE/EXIT SCANNERS
 Requires: Adafruit Fingerprint Sensor Library (Library Manager).
 Both scanners can identify a student for either event direction.
 This sketch outputs verified template IDs over USB serial. A trusted backend
 must atomically determine ENTRANCE vs EXIT from the student's latest event
 for the school day, shared by BOTH stations. Do not decide independently
 on the ESP32 or in two separate browser sessions.
*/
#include <HardwareSerial.h>
#include <Adafruit_Fingerprint.h>

static const int S1_RX = 16; // ESP32 RX1 <- Sensor 1 TX
static const int S1_TX = 17; // ESP32 TX1 -> Sensor 1 RX
static const int S2_RX = 26; // ESP32 RX2 <- Sensor 2 TX
static const int S2_TX = 27; // ESP32 TX2 -> Sensor 2 RX
static const uint32_t SENSOR_BAUD = 57600; // Confirm module configuration.

HardwareSerial sensor1Port(1);
HardwareSerial sensor2Port(2);
Adafruit_Fingerprint sensor1(&sensor1Port);
Adafruit_Fingerprint sensor2(&sensor2Port);

bool ready1 = false, ready2 = false;
unsigned long lastScan1 = 0, lastScan2 = 0;
const unsigned long SCAN_COOLDOWN_MS = 2500;

void initSensor(Adafruit_Fingerprint &sensor, HardwareSerial &port,
                int rxPin, int txPin, const char *label, bool &ready) {
  port.begin(SENSOR_BAUD, SERIAL_8N1, rxPin, txPin);
  sensor.begin(SENSOR_BAUD);
  ready = sensor.verifyPassword();
  Serial.print("QGHS_STATUS,");
  Serial.print(label);
  Serial.println(ready ? ",READY" : ",NOT_READY");
}

void waitForFingerRemoval(Adafruit_Fingerprint &sensor) {
  // Avoid reporting the same finger continuously while it remains on the glass.
  unsigned long started = millis();
  while (millis() - started < 4000) {
    uint8_t p = sensor.getImage();
    if (p == FINGERPRINT_NOFINGER) break;
    delay(80);
  }
}

void scanStation(Adafruit_Fingerprint &sensor, const char *station,
                 bool ready, unsigned long &lastScan) {
  if (!ready || millis() - lastScan < SCAN_COOLDOWN_MS) return;

  uint8_t p = sensor.getImage();
  if (p == FINGERPRINT_NOFINGER) return;
  if (p != FINGERPRINT_OK) return;

  p = sensor.image2Tz();
  if (p != FINGERPRINT_OK) {
    Serial.print("QGHS_SCAN_ERROR,"); Serial.print(station);
    Serial.println(",IMAGE_CONVERSION_FAILED");
    waitForFingerRemoval(sensor);
    return;
  }

  p = sensor.fingerFastSearch();
  if (p == FINGERPRINT_OK) {
    lastScan = millis();
    // Machine-readable event for the trusted local bridge/backend.
    // Never send fingerprint images or templates through this serial event.
    Serial.print("QGHS_SCAN,");
    Serial.print(station);
    Serial.print(",");
    Serial.print(sensor.fingerID);
    Serial.print(",");
    Serial.println(sensor.confidence);
  } else if (p == FINGERPRINT_NOTFOUND) {
    Serial.print("QGHS_SCAN_ERROR,");
    Serial.print(station);
    Serial.println(",NO_MATCH");
  } else {
    Serial.print("QGHS_SCAN_ERROR,");
    Serial.print(station);
    Serial.println(",SEARCH_FAILED");
  }
  waitForFingerRemoval(sensor);
}

void setup() {
  Serial.begin(115200); // USB serial to the local trusted bridge.
  delay(500);
  initSensor(sensor1, sensor1Port, S1_RX, S1_TX, "SENSOR_1", ready1);
  initSensor(sensor2, sensor2Port, S2_RX, S2_TX, "SENSOR_2", ready2);
  Serial.println("QGHS_READY,TWO_STATIONS_SHARED_ENTRANCE_EXIT");
}

void loop() {
  scanStation(sensor1, "SENSOR_1", ready1, lastScan1);
  scanStation(sensor2, "SENSOR_2", ready2, lastScan2);
  delay(20);
}
