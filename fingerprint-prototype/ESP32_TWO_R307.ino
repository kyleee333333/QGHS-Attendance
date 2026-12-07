/*
 QGHS CONNECT: TWO R307 UART DIAGNOSTIC SCAFFOLD
 Sensor 1 = Entrance, Sensor 2 = Exit.
 This is a UART relay test only, not a complete enrollment/matching/API sketch.
 Confirm the exact module pinout, power and logic levels before wiring.
*/
#include <HardwareSerial.h>
static const int S1_RX=16, S1_TX=17; // ESP32 RX <- R307 TX; ESP32 TX -> R307 RX
static const int S2_RX=26, S2_TX=27;
static const uint32_t BAUD=57600; // Confirm for your R307 modules.
HardwareSerial entrance(1), exitSensor(2);
void setup(){Serial.begin(115200);entrance.begin(BAUD,SERIAL_8N1,S1_RX,S1_TX);exitSensor.begin(BAUD,SERIAL_8N1,S2_RX,S2_TX);Serial.println("QGHS CONNECT: two R307 UART diagnostic ready.");Serial.println("S1 entrance; S2 exit. No biometric data is sent to any website.");}
void loop(){while(entrance.available())Serial.printf("[ENTRANCE S1] %02X\\n",entrance.read());while(exitSensor.available())Serial.printf("[EXIT S2] %02X\\n",exitSensor.read());delay(5);}
