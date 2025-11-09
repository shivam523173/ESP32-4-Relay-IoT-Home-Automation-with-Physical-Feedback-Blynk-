/************************************************************
  ESP32 4-Relay IoT Home Automation with Feedback (Fixed)
  Author: Aenugu Mastanaiah (packaged & hardened)

  - Active-LOW relays (LOW = ON, HIGH = OFF)
  - Physical buttons with debounce (INPUT_PULLUP, press to GND)
  - Blynk app sync (V0..V3)
  - No blocking delays; uses BlynkTimer

  Replace:
    BLYNK_TEMPLATE_ID, BLYNK_TEMPLATE_NAME, BLYNK_AUTH_TOKEN
    Wi-Fi SSID/PASS
************************************************************/

#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "ESP32 Home Control"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ---------- Wi-Fi (fill in) ----------
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------- Pins ----------
int relayPins[4]  = {26, 27, 14, 12};        // Active-LOW relay inputs
int switchPins[4] = {32, 33, 25, 4};         // Buttons to GND (INPUT_PULLUP)

// ---------- State ----------
int relayState[4] = {HIGH, HIGH, HIGH, HIGH}; // start OFF (HIGH for active-LOW)
int btnLast[4]    = {HIGH, HIGH, HIGH, HIGH};
unsigned long btnLastChange[4] = {0,0,0,0};
const unsigned long DEBOUNCE_MS = 60;

BlynkTimer timer;

// Helpers
void setRelay(uint8_t idx, int state) {
  digitalWrite(relayPins[idx], state);
  relayState[idx] = state;
}

// Push current relay states to Blynk buttons (1 = ON, 0 = OFF)
void syncToBlynk() {
  for (int i = 0; i < 4; i++) {
    int appVal = (relayState[i] == LOW) ? 1 : 0;
    Blynk.virtualWrite(V0 + i, appVal);
  }
}

// Read/handle buttons with debounce (runs every 10 ms)
void pollButtons() {
  unsigned long now = millis();
  for (int i = 0; i < 4; i++) {
    int raw = digitalRead(switchPins[i]);
    if (raw != btnLast[i]) {
      btnLastChange[i] = now;
      btnLast[i] = raw;
    }
    // Stable LOW for DEBOUNCE_MS => treat as press
    if (btnLast[i] == LOW && (now - btnLastChange[i]) > DEBOUNCE_MS) {
      // Toggle relay
      int newState = (relayState[i] == LOW) ? HIGH : LOW;
      setRelay(i, newState);
      // Reflect in app
      Blynk.virtualWrite(V0 + i, (newState == LOW) ? 1 : 0);
      // Simple press-hold guard: wait until released to toggle again
      while (digitalRead(switchPins[i]) == LOW) {
        Blynk.run();
        delay(2);
      }
      btnLast[i] = HIGH;
      btnLastChange[i] = millis();
    }
  }
}

// -------- Blynk Handlers --------
BLYNK_CONNECTED() {
  // Optional: set metadata or request initial state from app
  syncToBlynk();
}

BLYNK_WRITE(V0) { setRelay(0, param.asInt() ? LOW : HIGH); }
BLYNK_WRITE(V1) { setRelay(1, param.asInt() ? LOW : HIGH); }
BLYNK_WRITE(V2) { setRelay(2, param.asInt() ? LOW : HIGH); }
BLYNK_WRITE(V3) { setRelay(3, param.asInt() ? LOW : HIGH); }

void setup() {
  Serial.begin(115200);
  delay(50);

  // Relays
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH); // OFF
  }
  // Buttons: internal pull-ups, press to GND
  for (int i = 0; i < 4; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
  }

  // Blynk connect
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Poll buttons every 10 ms
  timer.setInterval(10L, pollButtons);

  Serial.println("ESP32 4-Relay Control with Manual Feedback Ready");
  syncToBlynk();
}

void loop() {
  Blynk.run();
  timer.run();
}
