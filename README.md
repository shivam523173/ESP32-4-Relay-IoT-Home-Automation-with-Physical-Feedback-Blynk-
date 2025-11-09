# ESP32 IoT Home Automation (4-Relay + Physical Switch Feedback)

This project allows controlling four electrical appliances using both the **Blynk IoT app** and **physical push buttons**. The ESP32 ensures real-time synchronization, so when a switch is pressed manually, the Blynk app updates automatically. Relays are **active-LOW**, meaning the load turns ON when the relay input is LOW.

---

## 🔥 Features
- Control appliances from **Blynk App**
- **Manual switch control** (press button to toggle)
- **Real-time sync** between app and physical switches
- Works on standard **ESP32 board**
- Stable & glitch-free relay control

---

## 🛠 Hardware Required
| Component | Quantity |
|----------|----------|
| ESP32 Development Board | 1 |
| 4-Channel Relay Module (Active-LOW) | 1 |
| Push Buttons / Switches | 4 |
| 5V Power Supply for Relay Module | 1 |
| Jumper Wires | as needed |

---

## 🔌 Pin Connections

### Relay Control
| Relay | ESP32 Pin |
|------|-----------|
| Relay 1 | GPIO 26 |
| Relay 2 | GPIO 27 |
| Relay 3 | GPIO 14 |
| Relay 4 | GPIO 12 |

### Manual Switch Control (Pull-Up Input)
| Switch | ESP32 Pin | Connection |
|--------|----------|-------------|
| Switch 1 | GPIO 32 | Between Pin and GND |
| Switch 2 | GPIO 33 | Between Pin and GND |
| Switch 3 | GPIO 25 | Between Pin and GND |
| Switch 4 | GPIO 4  | Between Pin and GND |

> Buttons are configured as **INPUT_PULLUP**, so connecting to GND triggers them.

---

## 📱 Blynk Setup
- Create a template in Blynk
- Add four **Button** widgets (Mode: Switch)
- Assign:
  - V0 → Relay 1  
  - V1 → Relay 2  
  - V2 → Relay 3  
  - V3 → Relay 4
- Copy your:
  - `BLYNK_TEMPLATE_ID`
  - `BLYNK_TEMPLATE_NAME`
  - `BLYNK_AUTH_TOKEN`
- Paste them into your code.

---

## 💻 Software Requirements
Install libraries:
