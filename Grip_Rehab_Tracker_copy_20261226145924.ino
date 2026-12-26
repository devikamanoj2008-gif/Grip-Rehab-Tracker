#define BLYNK_TEMPLATE_ID "xyz"
#define BLYNK_TEMPLATE_NAME "Grip Rehab Tracker"
#define BLYNK_AUTH_TOKEN "xzy"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Your Wi-Fi details:
char ssid[] = "wifi_name";
char pass[] = "Password";

const int FSR_PIN = 34; // Analog pin connected to FSR-402

Adafruit_MPU6050 mpu;
BlynkTimer timer;

// This runs every 250ms to send live data to Blynk
void sendSensorData() {
  // 1. Read Grip Force from FSR-402 (0 to 4095 on ESP32) -> map to 0-100%
  int rawForce = analogRead(FSR_PIN);
  int gripPercent = constrain(map(rawForce, 0, 4095, 0, 100), 0, 100);

  // 2. Read Wrist Tilt Angle from MPU-6050
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  int wristAngle = (int)(atan2(a.acceleration.x, a.acceleration.z) * 180.0 / PI);
  wristAngle = constrain(wristAngle, -90, 90);

  // 3. Send both values to Blynk Virtual Pins
  Blynk.virtualWrite(V0, gripPercent);
  Blynk.virtualWrite(V1, wristAngle);

  // Print to Serial Monitor for easy testing
  Serial.print("Grip Force: ");
  Serial.print(gripPercent);
  Serial.print("% | Wrist Angle: ");
  Serial.print(wristAngle);
  Serial.println(" deg");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22); // SDA = GPIO 21, SCL = GPIO 22

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found! Check wiring.");
    while (1) { delay(10); }
  }
  Serial.println("MPU6050 connected!");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Send data every 250 milliseconds (4 times per second)
  timer.setInterval(250L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
