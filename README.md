# Arduino Nano Multi-Sensor OLED Hub

An interactive, menu-driven multi-sensor and actuator system built with an **Arduino Nano** and a **0.96" SSD1306 OLED display**. 

> **About This Project:** I originally designed and built this project during high school to learn embedded C++, sensor interfacing, PWM motor control, and custom graphical UI design on microcontrollers.

---

## Features

* **Custom Boot Screen:** Displays a pixel-art startup logo, an animated progress bar, and an audio-visual chime using a piezo buzzer and onboard LED.
* **Interactive OLED Menu:** Navigate smoothly across 6 built-in tools using three tactile pushbuttons:
  1. **Distance Measurement (`HC-SR04`):** Real-time ultrasonic distance calculation in centimeters (`cm`) with out-of-range detection.
  2. **Servo Motor Test (`SG90`):** Live analog-to-angle control (`0°–180°`) via a potentiometer, showing both raw analog input and servo angle on screen.
  3. **Temperature & Humidity (`DHT22`):** Displays ambient temperature (`°C`) and relative humidity (`%`) with non-blocking sensor polling.
  4. **Light Level Monitor (`LDR`):** Reads ambient brightness (`0–1023`) and switches between custom **Sun (`BRIGHT`)** and **Moon (`DARK`)** pixel-art icons.
  5. **Stopwatch / Timer:** Built-in `MM:SS` timer with start/pause and reset controls.
  6. **Display Settings:** Live OLED screen contrast adjustment (`0–255`) using the potentiometer.

---

## Hardware Components

* **Microcontroller:** Arduino Nano (ATmega328P)
* **Display:** 0.96" I2C OLED Display (SSD1306, 128×64, Address `0x3C`)
* **Sensors:**
  * DHT22 Digital Temperature & Humidity Sensor
  * HC-SR04 Ultrasonic Distance Sensor
  * Photoresistor (LDR) + 10kΩ Resistor (voltage divider)
  * 10kΩ Rotary Potentiometer
* **Actuators & Feedback:**
  * SG90 Micro Servo Motor
  * Active Piezo Buzzer
* **Inputs:** 3× Tactile Pushbuttons

---

## Wiring & Pinout

![Wiring Diagram](./wiring-diagram.jpeg)
*(Tip: Upload your wiring diagram image to your repository and name it `wiring-diagram.png` so it displays here automatically.)*

| Component | Component Pin | Arduino Nano Pin | Notes |
| :--- | :--- | :--- | :--- |
| **OLED Display (SSD1306)** | `SDA` / `SCL` | **A4** / **A5** | I2C Address `0x3C`, `VCC` → `5V`, `GND` → `GND` |
| **Select Button** | Signal | **D2** | Other leg to `GND` (uses `INPUT_PULLUP`) |
| **Down Button** | Signal | **D3** | Other leg to `GND` (uses `INPUT_PULLUP`) |
| **Up Button** | Signal | **D4** | Other leg to `GND` (uses `INPUT_PULLUP`) |
| **DHT22 Sensor** | `DATA` | **D5** | `VCC` → `5V`, `GND` → `GND` |
| **Ultrasonic (HC-SR04)** | `ECHO` / `TRIG` | **D7** / **D8** | `VCC` → `5V`, `GND` → `GND` |
| **SG90 Servo Motor** | `Signal` (Orange) | **D9** | `VCC` (Red) → `5V`, `GND` (Brown) → `GND` |
| **Piezo Buzzer** | Positive (`+`) | **D12** | Negative (`-`) → `GND` |
| **LDR Light Sensor** | Analog Out | **A0** | Wired with a 10kΩ resistor to `GND` |
| **10kΩ Potentiometer** | Wiper (Middle) | **A1** | Outer pins connected to `5V` and `GND` |

---

## Controls & Navigation

* **Up Button (`D4`):** Move cursor up in the main menu / Start or Pause the stopwatch in **Timer** mode.
* **Down Button (`D3`):** Move cursor down in the main menu / Reset the stopwatch to `00:00` in **Timer** mode.
* **Select Button (`D2`):** Open the highlighted mode, or press again inside any mode to return to the main menu.
* **Potentiometer (`A1`):** Adjusts the servo angle in **Servo Test** mode and screen brightness in **Settings** mode.

---

## Installation & Setup

1. **Install the Arduino IDE** on your computer.
2. Open **Library Manager** (`Sketch` → `Include Library` → `Manage Libraries...`) and install:
   * `Adafruit GFX Library`
   * `Adafruit SSD1306`
   * `DHT sensor library` by Adafruit (along with `Adafruit Unified Sensor` if prompted)
3. Clone or download this repository and open the `.ino` sketch file.
4. Select **Board:** `Arduino Nano` (and **Processor:** `ATmega328P` or `ATmega328P (Old Bootloader)` depending on your board).
5. Select the correct **COM Port** and click **Upload**.

---

## Possible Future Improvements

* Add a custom 3D-printed enclosure to turn the breadboard prototype into a handheld pocket multi-tool.
* Integrate a DS3231 Real-Time Clock (RTC) module for accurate timekeeping.
* Add automatic threshold alerts (e.g., buzzer alarm when distance is too close or temperature exceeds a limit).
