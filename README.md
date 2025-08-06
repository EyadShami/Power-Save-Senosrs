
# Arduino Smart LED Control with Switch, PIR, and TMP

## Overview
This project shows how to control an **LED (or lamp/relay)** with an Arduino Uno using **one toggle switch** and **two sensors**:
- A **PIR motion sensor** turns the LED on for a short time when movement is detected.
- A **temperature sensor** forces the LED on if the ambient temperature exceeds **50 °C**.
- The **toggle switch** is a master enable; when open, the LED remains off and the sensors are ignored.

---

## Components Used
- **Arduino Uno** (or compatible board)
- **1x PIR motion sensor** 
- **1x temperature sensor**
- **1x Toggle switch**
- **1x LED** + 220 Ω resistor
- Breadboard and jumper wires
- USB cable (or external 5 V) for power

---

## Circuit Connections
- **Sensors & LED:**
  - **PIR OUT** connected to **pin 2**.
  - **TMP** middle pin connected to **A5** (analog read).
  - **LED anode** (long leg) connected to **pin 13** through a 220 Ω resistor.
  - **LED cathode** (short leg) to GND.
- **Switch:**
  - One leg connected to **pin 3**.
  - Other leg connected to **GND** (pull‑down via `INPUT_PULLUP` in code).
- **Power:**
  - Sensors’ Vcc to the +5 V rail.
  - All grounds tied to the Arduino GND.

---

## Code Logic
1. **Switch Control:**
   - Switch **open** (pin HIGH) &rarr; system disabled, LED forced **OFF**.
   - Switch **closed** (pin LOW) &rarr; system enabled, sensors active.

2. **Motion Trigger (PIR):**
   - When the PIR output goes HIGH, the LED turns **ON for 5 s** (`MOTION_TIME`).
   - Timer uses `millis()`, so other code keeps running.

3. **Temperature Trigger:**
   - TMP voltage is converted to Celsius.
   - If **temperature ≥ 50 °C**, the LED stays **ON** continuously until it cools below the threshold.

4. **Priority:**
   - While the system is enabled, the LED is **ON** if **either** trigger is active.
   - Re‑opening the switch immediately turns the LED **OFF** and disables triggers.

---

## Full circuit connections
![image alt](https://github.com/EyadShami/Power-Save-Senosrs/blob/1807d5d93766f37c69d56aba656a20b206691924/Power_Save_Sensors.png)

## Circuit Simulation
![image alt](https://github.com/EyadShami/Power-Save-Senosrs/blob/1807d5d93766f37c69d56aba656a20b206691924/Simulation.gif)
