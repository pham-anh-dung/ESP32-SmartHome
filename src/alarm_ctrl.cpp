#include "alarm_ctrl.h"
#include "config.h"

// Trang thai noi bo cua FSM & coi (dong goi kin bang static)
static AlarmState currentState = AlarmState::NORMAL;
static bool buzzerIsOn         = false;
static unsigned long lastBeepTime = 0;

// Bien phuc vu chong doi phim nut BOOT (INPUT_PULLUP -> tha la HIGH, bam la LOW)
static bool lastBtnReading         = HIGH;
static bool stableBtnState         = HIGH;
static unsigned long lastDebounceTime = 0;

// Ham phu noi bo: dat trang thai coi ngay lap tuc
static void setBuzzer(bool on, unsigned long now) {
  buzzerIsOn = on;
  lastBeepTime = now;
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

// Ham phu noi bo: tao nhip bip-bip khong chan CPU
static void updateBuzzerBeep(unsigned long now) {
  unsigned long interval = buzzerIsOn ? BUZZER_ON_MS : BUZZER_OFF_MS;
  if (now - lastBeepTime >= interval) {
    setBuzzer(!buzzerIsOn, now);
  }
}

// Ham phu noi bo: chong doi phim 50ms + bat dung 1 nhip khi vua an xuong
static bool readButtonPressed(unsigned long now) {
  bool reading = digitalRead(BOOT_BTN_PIN);

  if (reading != lastBtnReading) {
    lastDebounceTime = now;
    lastBtnReading = reading;
  }

  if (now - lastDebounceTime >= DEBOUNCE_DELAY_MS) {
    if (reading != stableBtnState) {
      stableBtnState = reading;
      if (stableBtnState == LOW) {
        return true; // Vua bam nut thanh cong!
      }
    }
  }
  return false;
}

void alarmInit() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(LED_BUILTIN_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(BOOT_BTN_PIN, INPUT_PULLUP);
  Serial.println("Alarm FSM & BOOT Button (Debounce) OK");
}

AlarmState alarmUpdate(const SensorData &data) {
  unsigned long now = millis();

  // 1. Dieu khien den chieu sang theo BH1750
  digitalWrite(LED_PIN, (data.lux < LUX_THRESHOLD) ? HIGH : LOW);

  // 2. Cap nhat LED_BUILTIN & in log 1 nhip khi PIR doi trang thai
  if (data.motionEvent) {
    digitalWrite(LED_BUILTIN_PIN, data.motion ? HIGH : LOW);
    if (data.motion) {
      Serial.printf("[%lus] >>> PHAT HIEN CHUYEN DONG! (HIGH)\n", now / 1000);
    } else {
      Serial.printf("[%lus] Khong con chuyen dong (LOW)\n", now / 1000);
    }
  }

  // 3. Kiem tra dieu kien nguy hiem & doc nut bam BOOT
  bool envWarning = (data.temperature < TEMP_MIN_THRESHOLD) ||
                    (data.humidity > HUMID_MAX_THRESHOLD);
  bool hazard     = envWarning || data.motion;
  bool btnClicked = readButtonPressed(now);

  // 4. May trang thai huu han (FSM) dieu khien coi bao dong
  switch (currentState) {
    case AlarmState::NORMAL:
      if (hazard) {
        currentState = AlarmState::ALARMING;
        setBuzzer(true, now);
        Serial.printf("[%lus] [FSM] NORMAL -> ALARMING\n", now / 1000);
      }
      break;

    case AlarmState::ALARMING:
      if (!hazard) {
        currentState = AlarmState::NORMAL;
        setBuzzer(false, now);
        Serial.printf("[%lus] [FSM] ALARMING -> NORMAL\n", now / 1000);
      } else if (btnClicked) {
        currentState = AlarmState::MUTED;
        setBuzzer(false, now);
        Serial.printf("[%lus] [FSM] ALARMING -> MUTED (Tat tieng)\n", now / 1000);
      } else {
        updateBuzzerBeep(now);
      }
      break;

    case AlarmState::MUTED:
      if (!hazard) {
        currentState = AlarmState::NORMAL;
        Serial.printf("[%lus] [FSM] MUTED -> NORMAL (Tu dong san sang lai)\n", now / 1000);
      } else if (btnClicked) {
        currentState = AlarmState::ALARMING;
        setBuzzer(true, now);
        Serial.printf("[%lus] [FSM] MUTED -> ALARMING (Mo lai coi)\n", now / 1000);
      }
      break;
  }

  return currentState;
}