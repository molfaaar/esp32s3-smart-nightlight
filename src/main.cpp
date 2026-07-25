#include <Arduino.h>


constexpr uint8_t LED_PIN = 4;
constexpr uint8_t LDR_PIN = 5;
constexpr uint8_t BUTTON_PIN = 13;

constexpr uint16_t LDR_THRESHOLD = 2500;
constexpr uint16_t DEBOUNCE_DELAY = 50;


enum NightlightMode {
  MODE_AUTO = 0,
  MODE_ON,
  MODE_OFF,
  MODE_COUNT
};


NightlightMode currentMode = MODE_AUTO;
bool lastButtonState = HIGH;
uint32_t lastDebounceTime = 0;


void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
}


void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);
  if (buttonState != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    static bool stableButtonState = HIGH;
    if (buttonState != stableButtonState) {
      stableButtonState = buttonState;
      if (stableButtonState == LOW) {
        currentMode = static_cast<NightlightMode>((currentMode + 1) % MODE_COUNT);
        Serial.print("Mode changed to: ");
        Serial.println(currentMode);
      }
    }
  }

  lastButtonState = buttonState;

  switch (currentMode) {
    case MODE_AUTO: {
      int lightLevel = analogRead(LDR_PIN);
      digitalWrite(LED_PIN, lightLevel < LDR_THRESHOLD ? HIGH : LOW);
      break;
    }
    case MODE_ON:
      digitalWrite(LED_PIN, HIGH);
      break;
    case MODE_OFF:
      digitalWrite(LED_PIN, LOW);
      break;
  }
}