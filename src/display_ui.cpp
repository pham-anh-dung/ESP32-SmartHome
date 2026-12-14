#include "display_ui.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
static unsigned long lastDisplayTime = 0;

bool displayInit() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println("Khong tim thay man hinh OLED!");
    return false;
  }

  display.clearDisplay();
  display.display();
  Serial.println("OLED SSD1306 OK");
  return true;
}

void displayUpdate(const SensorData &data, AlarmState alarmState) {
  unsigned long now = millis();
  if (now - lastDisplayTime < DISPLAY_INTERVAL) {
    return;
  }
  lastDisplayTime = now;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.printf("Nhiet do: %.1f %cC", data.temperature, 247);

  display.setCursor(0, 14);
  display.printf("Do am: %.1f %%", data.humidity);

  display.setCursor(0, 28);
  if (data.lux < LUX_THRESHOLD) {
    display.println("TROI TOI");
  } else if (data.lux < LUX_WARM_THRESHOLD) {
    display.println("TROI SANG AM AP");
  } else {
    display.println("TROI SANG RUC RO");
  }

  bool envWarning = (data.temperature < TEMP_MIN_THRESHOLD) ||
                    (data.humidity > HUMID_MAX_THRESHOLD);
  if (envWarning) {
    display.setCursor(0, 40);
    display.println("WARNING!!!");
  }
  if (data.motion) {
    display.setCursor(0, 52);
    display.println("CO CHUYEN DONG!");
  }

  if (alarmState == AlarmState::MUTED) {
    display.setCursor(86, 14);
    display.print("[MUTE]");
  }
  display.display();
}