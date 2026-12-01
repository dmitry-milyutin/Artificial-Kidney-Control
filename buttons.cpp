#include <Arduino.h>
#include "config.h"
#include "buttons.h"

static const unsigned long ESTOP_HOLD_MS = 50;

static bool estopLatched = false;
static unsigned long lowSince = 0;
static unsigned long startSince = 0;

void btnBegin() {
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  pinMode(PIN_START, INPUT_PULLUP);
}

bool btnEstop() {
  if (estopLatched) return true;

  if (digitalRead(PIN_ESTOP) == LOW) {
    if (lowSince == 0) lowSince = millis();

    if (millis() - lowSince >= ESTOP_HOLD_MS) {
      estopLatched = true;
      return true;
    }

    return false;
  }

  lowSince = 0;
  return false;
}

bool btnStartHeld(unsigned long ms) {
  if (digitalRead(PIN_START) == LOW) {
    if (startSince == 0) startSince = millis();
    return millis() - startSince >= ms;
  }

  startSince = 0;
  return false;
}
