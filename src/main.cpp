#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <BH1750.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define BUZZER_PIN 18
#define PIR_PIN 27
#define LED_BUILTIN_PIN 2
#define LED_PIN 13
#define LUX_THRESHOLD 50.0

unsigned long lastDhtTime = 0;
const unsigned long DHT_INTERVAL = 2000;

int lastState = LOW;
float t = 25.0; // han che coi keu oan lan dau
float h = 50.0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

BH1750 lightMeter;
unsigned long lastLuxTime = 0;
const unsigned long LUX_INTERVAL = 1000;
float lux = 100.0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  dht.begin(); 
  Serial.println("Bat dau test DHT11...");
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Khong tim thay man hinh OLED!");
    for (;;);
  }
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_BUILTIN_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN_PIN, LOW);
  Serial.println("Dang khoi dong HC-SR501...");
  Serial.println("Cho 30 - 60 giay de cam bien on dinh nhiet do phong nha bro");
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (lightMeter.begin()){
    Serial.println("BH1750 OK");
  }else{
    Serial.println("BH1750 ERROR");
  }
}

void loop() {
  int currentState = digitalRead(PIR_PIN);

if (millis() - lastDhtTime >= DHT_INTERVAL) {
  lastDhtTime = millis();
  float newH = dht.readHumidity();
  float newT = dht.readTemperature();
  if (isnan(newH) || isnan(newT)) {
    Serial.println("Loi doc cam bien DHT11! Kiem tra lai day cam.");
  } else {
    h = newH;
    t = newT;
  }
}

if (millis() - lastLuxTime >= LUX_INTERVAL){
  lastLuxTime = millis();
  float newLux = lightMeter.readLightLevel();
  if(newLux >= 0){
    lux = newLux;
    Serial.print("Anh sang: ");
    Serial.print(lux, 1);
    Serial.println(" lx");
  }else {
    Serial.println("Loi doc cam bien BH1750! Kiem tra lai day cam.");
  }
}

display.clearDisplay();
display.setTextSize(1);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0,0);
display.printf("Nhiet do: %.1f %cC", t, 247);
display.setCursor(0,14);
display.printf("Do am: %.1f %%", h);

if(t < 20 || h > 75 || currentState == HIGH) {
  digitalWrite(BUZZER_PIN, HIGH);
  if((t < 20 || h > 75 ) && currentState == LOW) {
    display.setCursor(0,40);
    display.println("WARNING!!! ");
  } else if(( t >= 20 && h <= 75 )&& currentState == HIGH) {
    display.setCursor(0,52);
    display.println("CO CHUYEN DONG! ");
  } else if((t < 20 || h > 75) && currentState == HIGH) {
    display.setCursor(0,40);
    display.println("WARNING!!! ");
    display.setCursor(0,52);
    display.println("CO CHUYEN DONG! ");
  }
    } else {
  digitalWrite(BUZZER_PIN, LOW); 
}
if(lux < LUX_THRESHOLD){
  digitalWrite(LED_PIN, HIGH);
  display.setCursor(0, 28);
  display.println("TROI TOI");
}
else if(lux < 300){
  digitalWrite(LED_PIN, LOW);
  display.setCursor(0,28);
  display.println("TROI SANG AM AP");
} else if(lux >= 300){
  digitalWrite(LED_PIN, LOW);
  display.setCursor(0,28);
  display.println("TROI SANG RUC RO");
}

if (currentState != lastState) {
    if (currentState == HIGH) {
      digitalWrite(LED_BUILTIN_PIN, HIGH);
      Serial.print("[");
      Serial.print(millis() / 1000);
      Serial.println("s] >>> PHAT HIEN CHUYEN DONG! (HIGH)");
    } else {
      digitalWrite(LED_BUILTIN_PIN, LOW); 
      Serial.print("[");
      Serial.print(millis() / 1000);
      Serial.println("s] Khong con chuyen dong (LOW)");
    }
    lastState = currentState;
  }
  display.display();
  delay(50);
}

























