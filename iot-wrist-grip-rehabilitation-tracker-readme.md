# IoT Wrist & Grip Rehabilitation Tracker

*(Dual-Mode Rehab / Assist Prototype)*

A low-cost, wearable Internet of Things (IoT) rehabilitation and assistive prototype designed for individuals with **Radial Club Hand** and patients recovering from **wrist or forearm fractures**. Built around an **ESP32-WROOM-32** microcontroller, the system captures real-time grip force and wrist orientation metrics, streaming live telemetry to a **Blynk Cloud** dashboard for remote progress tracking and clinical assessment.

* **Current Phase:** Stage 1 — Sensing, Telemetry & Real-Time Monitoring
* **Target Form Factor:** Non-invasive, modular wearable mounted via standard compression wraps / elastic bandages
* **Estimated Prototype BOM Cost:** \~₹1,100 – ₹1,300 (INR)

---

## 1. Key Features

* **Real-Time Grip Force Monitoring:** Quantifies applied grip pressure via a thin-film Force Sensitive Resistor (FSR-402), normalizing 12-bit analog ADC readings (`0–4095`) into an intuitive `0–100%` scale.
* **Wrist Pitch / Tilt Angle Tracking:** Measures wrist flexion/extension orientation (`-90°` to `+90°`) using 3-axis accelerometer data over I2C.
* **Non-Blocking Cloud Telemetry:** Streams sensor data to **Blynk Cloud** at **4 Hz (250 ms intervals)** using `BlynkTimer` to maintain uninterrupted Wi-Fi and cloud heartbeat stability.
* **Cross-Platform Live Dashboard:** Accessible via web console and mobile app with dedicated real-time gauges for **Grip Force (`V0`)** and **Wrist Angle (`V1`)**.
* **Zero-Cost Software Stack:** Developed entirely with open-source and free-tier student tools (Arduino IDE, Espressif ESP32 Core, Blynk Cloud).
* **Scalable Dual-Mode Architecture:** Engineered to expand from passive **Rehab Mode** (Stage 1) into active **Assist Mode** (Stage 2) with servo actuation and Edge Impulse gesture classification.

---

## 2. System Architecture & Data Flow

```text
[ FSR-402 Pressure Sensor ] ──(Voltage Divider -> GPIO 34 ADC)──┐
                                                                ├──► [ ESP32-WROOM-32 ] ──(Wi-Fi / MQTT)──► [ Blynk Cloud ]
[ MPU-6050 6-Axis IMU ]     ──(I2C: SDA 21, SCL 22)─────────────┘                                                │
                                                                                                                 ▼
                                                                                                  [ Web & Mobile Dashboard ]
                                                                                                    • V0: Grip Force (0–100%)
                                                                                                    • V1: Wrist Angle (-90° to +90°)
```

---

## 3. Hardware Bill of Materials (BOM)

| Component | Model / Specification | Role in System | Est. Cost (INR) |
| :--- | :--- | :--- | :--- |
| **Microcontroller** | ESP32-WROOM-32 (38-Pin Dev Board) | Core MCU, 12-bit ADC, 2.4 GHz Wi-Fi telemetry | ₹420 – ₹525 |
| **Pressure Sensor** | FSR-402 (0.5" Thin-Film Resistive) | Measures palmar/finger grip force | ₹180 – ₹250 |
| **Motion Sensor** | GY-521 MPU-6050 (3-Axis Accel + Gyro) | Tracks wrist pitch/tilt orientation via I2C | ₹140 – ₹195 |
| **Pull-Down Resistor** | 10 kΩ Carbon Film Resistor | Forms voltage divider with FSR-402 | ₹15 – ₹20 |
| **Prototyping Base** | Solderless Breadboard + Jumper Wires | Solder-free circuit assembly & sensor routing | ₹150 – ₹250 |
| **Wearable Mount** | Compression Wrap / Elastic Bandage | Secures sensors to forearm & hand | ₹0 – ₹100 |

---

## 4. Hardware Pinout & Wiring Specification

| Sensor / Module | Module Pin | ESP32 Pin | Interface / Notes |
| :--- | :--- | :--- | :--- |
| **MPU-6050** | `VCC` | `3.3V` | Regulated 3.3V power supply |
| **MPU-6050** | `GND` | `GND` | Common ground |
| **MPU-6050** | `SDA` | `GPIO 21` | Default ESP32 I2C Data |
| **MPU-6050** | `SCL` | `GPIO 22` | Default ESP32 I2C Clock |
| **FSR-402** | `Pin 1` | `3.3V` | Excitation voltage |
| **FSR-402** | `Pin 2` | `GPIO 34` + `10kΩ → GND` | Analog ADC1 input with pull-down divider |

---

## 5. Software & Cloud Configuration

* **IDE & Toolchain:** Arduino IDE `2.3.11` with `esp32` board package (`v3.3.12` by Espressif Systems)
* **Firmware Libraries:**
  * `WiFi.h`
  * `BlynkSimpleEsp32.h` (`Blynk`)
  * `Wire.h`
  * `Adafruit_MPU6050`
  * `Adafruit_Sensor`
* **Cloud Platform:** Blynk IoT Console (`Template Name: Grip Rehab Tracker`)
* **Virtual Pin Mapping:**
  * `V0` — **Grip Force** (`Integer`, Range: `0` to `100`, Widget: Radial Gauge)
  * `V1` — **Wrist Angle** (`Integer`, Range: `-90` to `90`, Widget: Radial Gauge)
* **Compiled Footprint:** 948,459 bytes Flash (72%) / 49,572 bytes Dynamic RAM (15%)

---

## 6. Getting Started

1. **Install Arduino IDE** and add the **ESP32** board package via Boards Manager.
2. **Install Libraries** via Library Manager: `Blynk`, `Adafruit MPU6050`, and `Adafruit Unified Sensor`.
3. **Create a Blynk Template** with two Virtual Pin datastreams (`V0`: Integer `0–100`, `V1`: Integer `-90–90`) and add two Gauge widgets to the Web Dashboard.
4. **Update Credentials** in `Grip_Rehab_Tracker.ino` (replace placeholders with your own keys before flashing):

   ```cpp
   #define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
   #define BLYNK_TEMPLATE_NAME "Grip Rehab Tracker"
   #define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
   
   char ssid[] = "YOUR_WIFI_NAME";
   char pass[] = "YOUR_WIFI_PASSWORD";
   ```

   *(Note: Never commit real tokens or Wi-Fi passwords to a public repository.)*
5. **Select Board & Upload:** Choose `ESP32 Dev Module`, select the active COM port, and upload. Open Serial Monitor at `115200` baud to verify live readings.

---

## 7. Development Roadmap

* **Stage 1 (Current):** Firmware development, Blynk Cloud telemetry pipeline, breadboard prototyping, and baseline sensor calibration.
* **Stage 2 (Planned):** Wearable enclosure/strap integration, session history logging, and threshold-triggered mechanical actuation (**Assist Mode**).
* **Stage 3 (Future):** On-device rehabilitation exercise recognition using **Edge Impulse** TinyML models.

---

## 8. Acknowledgments

Initial starter firmware and documentation were developed with AI-assisted prototyping and verified in Arduino IDE 2.3.11.