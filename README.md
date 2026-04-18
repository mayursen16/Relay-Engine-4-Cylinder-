# ESP8266 4-Relay Diesel Engine Simulator

A realistic **diesel engine sound simulator** using an ESP8266 and 4 relays.
This project mimics the firing sequence of a 4-cylinder diesel engine with **timing variation, pulse shaping, and smooth acceleration** to create a natural engine-like sound.

---

##  Features

*  Realistic **diesel engine sound simulation**
*  4-cylinder firing order: **1-3-4-2**
*  Active LOW relay control
*  Smooth **crank → idle acceleration**
*  Diesel-style **short pulse “knock” effect**
*  Random **timing jitter** for mechanical realism
*  Push-button **start/stop control**
*  Non-blocking engine loop (uses `millis()`)

---

##  Hardware Required

* ESP8266 (NodeMCU / Wemos D1 Mini)
* 4-Channel Relay Module (Active LOW)
* Push Button
* Jumper Wires
* Power Supply (5V for relays)

---

## 🔌 Pin Configuration

| Component   | ESP8266 Pin |
| ----------- | ----------- |
| Relay 1     | D1          |
| Relay 2     | D2          |
| Relay 3     | D3          |
| Relay 4     | D4          |
| Push Button | D5          |

> Relays are **Active LOW**
> LOW = ON, HIGH = OFF

---

## ⚙️ Working Principle

This project simulates a diesel engine by controlling relay switching timing:

###  Firing Order

The relays fire in sequence:

```
1 → 3 → 4 → 2
```

###  Diesel Sound Simulation

* Each relay generates a **short pulse (knock)**
* Delay between pulses controls engine speed
* Random timing variation adds **natural vibration feel**

###  Acceleration

* Starts at slow crank speed
* Gradually increases to idle RPM
* Uses exponential timing reduction for smooth ramp-up

---

## Key Concepts Used

* `millis()` based timing (non-blocking)
* Pulse-width control for relay triggering
* Random jitter for realism
* Array-based firing sequence
* Debounced button input

---

##  How to Use

1. Upload the code to ESP8266
2. Connect hardware as per pin configuration
3. Power ON the system
4. Press the button to:

   * Start engine simulation
   * Press again to stop

---

##  Adjustable Parameters
You can tweak these values in code:

```cpp
int baseDelay = 250;   // Starting speed
int minDelay = 90;     // Idle speed
int pulseWidth = 25;   // Knock duration
int jitterRange = 15;  // Random variation
float accelFactor = 0.985; // Acceleration curve
```

---

##  Important Notes

* Relay modules are **mechanical** and not designed for very high-speed switching
* Avoid extremely low delay values to prevent relay damage
* For better realism, consider:

  * Solenoids instead of relays
  * Adding a buzzer for sound enhancement

---

## Future Improvements

* WiFi-based control dashboard
* RPM control using potentiometer
* Engine modes (idle, race, eco)
* Misfire simulation
* Sound amplifier integration

---

## Project Idea

This project is great for:

* Educational demos
* IoT experimentation
* Engine timing visualization
* Fun mechanical simulations 

---

## 📜 License

This project is open-source and free to use for learning and development.

---

## 🙌 Author

Developed by **Mayur Sen**

---
