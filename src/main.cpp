#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "sensor_manager.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
SensorData sensors;

void setup() {
  Serial.begin(SERIAL_BAUD);

  // Phai mo bus I2C truoc khi khoi tao OLED va BH1750
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println("Khong tim thay man hinh OLED!");
    for (;;);
  }

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(LED_BUILTIN_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  sensorInit();
}

void loop() {
  sensorUpdate(sensors);

  if (sensors.motionEvent) {
    digitalWrite(LED_BUILTIN_PIN, sensors.motion ? HIGH : LOW);
    if (sensors.motion) {
      Serial.printf("[%lus] >>> PHAT HIEN CHUYEN DONG! (HIGH)\n", millis() / 1000);
    } else {
      Serial.printf("[%lus] Khong con chuyen dong (LOW)\n", millis() / 1000);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.printf("Nhiet do: %.1f %cC", sensors.temperature, 247);
  display.setCursor(0, 14);
  display.printf("Do am: %.1f %%", sensors.humidity);

  bool envWarning = (sensors.temperature < TEMP_MIN_THRESHOLD) ||
                    (sensors.humidity > HUMID_MAX_THRESHOLD);

  if (envWarning || sensors.motion) {
    digitalWrite(BUZZER_PIN, HIGH);
    if (envWarning) {
      display.setCursor(0, 40);
      display.println("WARNING!!!");
    }
    if (sensors.motion) {
      display.setCursor(0, 52);
      display.println("CO CHUYEN DONG!");
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  display.setCursor(0, 28);
  if (sensors.lux < LUX_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
    display.println("TROI TOI");
  } else if (sensors.lux < LUX_WARM_THRESHOLD) {
    digitalWrite(LED_PIN, LOW);
    display.println("TROI SANG AM AP");
  } else {
    digitalWrite(LED_PIN, LOW);
    display.println("TROI SANG RUC RO");
  }

  display.display();
  delay(50);
}