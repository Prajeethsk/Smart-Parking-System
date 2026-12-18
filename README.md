# Smart Parking Lot System

An Arduino-based automated parking management prototype that tracks vehicle entry and exit, controls a servo-driven barrier gate, and displays real-time slot availability (up to 4 slots) on a 16×2 I2C LCD[cite: 4, 11, 14, 15, 16]. Developed as a multidisciplinary B.Tech project at Vellore Institute of Technology (VIT), Chennai[cite: 1, 4, 5].

## Overview

Urban parking facilities often suffer from manual bottlenecks, lack of real-time occupancy visibility, and unnecessary congestion[cite: 4, 10, 12]. This project implements a small-scale proof-of-concept using an Arduino Uno microcontroller, two Infrared (IR) sensors for entry/exit detection, a servo motor gate, and a 16×2 LCD connected over I2C[cite: 4, 11, 14, 15, 16].

### Key Features
- **Automated Entry & Exit Detection:** Entry (IR1) and exit (IR2) IR sensors trigger `LOW` on vehicle detection with sub-100 ms response times[cite: 4, 15, 16].
- **Dynamic Slot Tracking:** Maintains an initial capacity of 4 slots, decrementing on entry and incrementing on exit[cite: 11, 15, 16, 17].
- **Gate Access Control:** Opens the servo barrier to `0°` when slots are available and keeps it closed at `100°` when full[cite: 4, 14, 15, 19].
- **Real-Time LCD Feedback:** Shows welcome/slot counts (e.g., `WELCOME!` / `Slot Left: 3`) and displays `SORRY :( / Parking Full` for 3 seconds when capacity reaches 0[cite: 4, 15, 21].
- **State Flag Guarding:** Uses `flag1` and `flag2` to sequence entry/exit events and prevent duplicate counts before closing the gate after a 1-second delay[cite: 15, 17, 19].

## Hardware Components

| Component | Qty | Function |
| :--- | :---: | :--- |
| Arduino Uno (ATmega328P) | 1 | Central controller processing inputs and outputs |
| IR Sensor Modules | 2 | Detect vehicle presence at entry and exit |
| Servo Motor | 1 | Actuates the parking barrier gate |
| 16×2 LCD Display | 1 | Displays slot availability and status messages |
| I2C Module (PCF8574) | 1 | Enables 2-wire (`SDA`/`SCL`) LCD control at address `0x27` |
| Breadboard & Jumper Wires | 1 / As req. | Prototyping and circuit interconnects |
| Power Supply (5V, 2A Adapter) | 1 | Regulated 5V DC power source (USB also supported) |[cite: 14, 15, 18]

## Pin Configuration

| Subsystem / Signal | Arduino Pin | Notes |
| :--- | :---: | :--- |
| IR Sensor 1 — Entry (`IR1`) | Digital Pin 2 | Active `LOW` detection |
| IR Sensor 2 — Exit (`IR2`) | Digital Pin 3 | Active `LOW` detection |
| Servo Motor Signal | Digital Pin 4 | PWM (`0°` open, `100°` closed) |
| LCD I2C `SDA` | `A4` | I2C bus |
| LCD I2C `SCL` | `A5` | I2C bus |
| Serial Monitor | — | 9600 bps |[cite: 15]

## Working Logic

1. **Initialization:** Sets `Slot = 4`, positions the servo at `100°` (closed), and initializes the LCD[cite: 15, 16, 17].
2. **Vehicle Entry (`IR1 == LOW`):**
   - If `flag1 == 0` and `Slot > 0`: sets `flag1 = 1`, rotates servo to `0°`, decrements `Slot`, and updates the LCD[cite: 15, 17, 18].
   - If `flag1 == 0` and `Slot == 0`: displays `SORRY / Parking Full` for 3 seconds and keeps the gate closed[cite: 15, 16, 17].
3. **Vehicle Exit (`IR2 == LOW`):**
   - If `flag2 == 0`: sets `flag2 = 1`, rotates servo to `0°`, increments `Slot`, and updates the LCD[cite: 15, 17, 18].
4. **Gate Reset:** Once both `flag1 == 1` and `flag2 == 1`, waits 1 second, returns the servo to `100°`, and resets both flags to `0`[cite: 15, 17, 18].

## Software & Libraries

- **Language / IDE:** Embedded C in the [Arduino IDE](https://www.arduino.cc)[cite: 15, 18, 24]
- **Libraries:** `Wire.h`, `LiquidCrystal_I2C.h` (address `0x27`, 16×2), `Servo.h`[cite: 18]

## Limitations & Future Work

- **Current Limitations:** Capped at 4 slots, sensitive to ambient/outdoor IR interference, and lacks vehicle-type classification[cite: 11, 22].
- **Planned Enhancements:** Mobile app integration, cloud/IoT dashboards (e.g., AWS IoT or Google Firebase), YOLO-based camera detection, license plate recognition, smart city integration, and solar power[cite: 23].

## Authors & Affiliation

- **Team:** Dhvani Vora, Sanjay S, Prajeeth S, Atharsh S, Rohith B
