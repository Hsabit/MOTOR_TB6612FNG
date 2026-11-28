# TB6612FNG Motor Driver Library

An updated and cross-platform Arduino library for controlling DC motors using the **TB6612FNG** dual motor driver. This is an active maintenance fork designed to support modern **ESP32 Arduino Core v3.0+** alongside standard Arduino and AVR/ARM microcontrollers.

---

## Features
* **Cross-Platform Support:** Works seamlessly on standard Arduino boards (Uno, Mega, Nano, etc.) as well as ESP32 chips (ESP32, ESP32-S3, ESP32-C3, etc.).
* **Modern ESP32 API:** Fully updated for ESP32 Arduino Core v3.x+ utilizing `ledcAttach` and dynamic channel/frequency handling.
* **Safe Standby Pin Handling:** Uses sentinel values (`-1`) to safely support optional STBY pin wiring without overriding unrelated GPIOs.
* **Flexible PWM Control:** Dynamic calculation of PWM maximum resolution limits.

---

## Pin Wiring

| TB6612FNG Pin | Description | Microcontroller Connection |
| :--- | :--- | :--- |
| **VM** | Motor Power Supply | External Motor Power (e.g., 4.5V - 13.5V) |
| **VCC** | Logic Power Supply | 3.3V or 5V (Match your MCU logic level) |
| **GND** | Ground | Common Ground |
| **STBY** | Standby Control | Digital Pin (or tie permanently to VCC) |
| **PWMA** | Motor A PWM Speed | PWM-capable Pin |
| **AIN1** | Motor A Input 1 | Digital Pin |
| **AIN2** | Motor A Input 2 | Digital Pin |
| **PWMB** | Motor B PWM Speed | PWM-capable Pin |
| **BIN1** | Motor B Input 1 | Digital Pin |
| **BIN2** | Motor B Input 2 | Digital Pin |

---

## Installation

### PlatformIO
Add the library to your `platformio.ini` dependencies or clone this repository into your project's `lib` folder.

### Arduino IDE
1. Download or clone this repository as a `.zip` file.
2. In the Arduino IDE, go to **Sketch** -> **Include Library** -> **Add .ZIP Library...** and select the downloaded file.

---

## Basic Usage Example

```cpp
#include <Arduino.h>
#include <TB6612FNGmotors.h>
TB6612FNGmotors motors(4,14,12,13,17,18,16);

void setup() {
    motors.enableDriver();
}

void loop() {
    motors.backwardMotorA(255);
    motors.forwardMotorB(255);
    delay(2000);
    // motors.stopMotors();
    delay(2000);

}
```

---

# License

This project is licensed under the GNU Lesser General Public License v2.1 (LGPL-2.1). See the LICENSE file for details.
