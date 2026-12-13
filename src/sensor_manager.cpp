#include "sensor_manager.h"
#include "config.h"
#include <DHT.h>
#include <BH1750.h>

// Dong goi noi bo (Internal Linkage) - main.cpp khong dung duoc vao may bien nay
static DHT dht(DHTPIN, DHTTYPE);
static BH1750 lightMeter;

static unsigned long lastDhtTime = 0;
static unsigned long lastLuxTime = 0;

// Bien dung chung giua ISR va loop() -> bat buoc co volatile
static volatile bool pirRawState = false;
static volatile bool pirChanged  = false;

// Ham ngat ngoai dat trong RAM noi (IRAM_ATTR)
// Luat sat: sieu ngan, cam goi Serial, delay, hay I2C trong nay
void IRAM_ATTR pirISR() {
  pirRawState = (digitalRead(PIR_PIN) == HIGH);
  pirChanged  = true;
}

void sensorInit() {
  dht.begin();
  Serial.println("DHT11 OK");

  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, BH1750_I2C_ADDR)) {
    Serial.println("BH1750 OK");
  } else {
    Serial.println("BH1750 ERROR");
  }

  pinMode(PIR_PIN, INPUT);
  pirRawState = (digitalRead(PIR_PIN) == HIGH);

  // CHANGE: kich ngat o ca canh len (co nguoi) va canh xuong (het nguoi)
  attachInterrupt(digitalPinToInterrupt(PIR_PIN), pirISR, CHANGE);
  Serial.println("HC-SR501 (ISR) OK - Cho 30-60s on dinh nhiet do phong...");
}

void sensorUpdate(SensorData &data) {
  unsigned long now = millis();

  // 1. Doc DHT11 theo chu ky rieng (2000ms)
  if (now - lastDhtTime >= DHT_INTERVAL) {
    lastDhtTime = now;
    float newH = dht.readHumidity();
    float newT = dht.readTemperature();

    if (isnan(newH) || isnan(newT)) {
      Serial.println("Loi doc cam bien DHT11! Kiem tra lai day cam.");
    } else {
      data.humidity    = newH;
      data.temperature = newT;
    }
  }

  // 2. Doc BH1750 theo chu ky rieng (1000ms)
  if (now - lastLuxTime >= LUX_INTERVAL) {
    lastLuxTime = now;
    float newLux = lightMeter.readLightLevel();

    if (newLux >= 0) {
      data.lux = newLux;
      Serial.printf("Anh sang: %.1f lx\n", data.lux);
    } else {
      Serial.println("Loi doc cam bien BH1750! Kiem tra lai day cam.");
    }
  }

  // 3. Doc co ISR trong vung gang (Critical Section) de chong Race Condition
  noInterrupts();
  bool hasChanged  = pirChanged;
  bool latestState = pirRawState;
  pirChanged       = false;
  interrupts();

  data.motion      = latestState;
  data.motionEvent = hasChanged;
}














