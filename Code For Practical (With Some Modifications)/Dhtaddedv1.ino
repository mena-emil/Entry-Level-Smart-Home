#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include "DHT.h"

SoftwareSerial myserial(5, 6);
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define MQPin    A0
#define buzzer   7
#define DHTPIN   2
#define DHTTYPE  DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  myserial.begin(9600);
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(11, OUTPUT);

  lcd.init();
  lcd.backlight();
  pinMode(MQPin, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

  dht.begin();

  lcd.setCursor(3, 1);
  lcd.print("GAS DETECTOR");
  lcd.setCursor(1, 0);
  lcd.print("Temp & Humidity");
  delay(2500);
  lcd.clear();
}

void loop() {
  if (myserial.available()) {
    char rx = myserial.read();
    if      (rx == 'a') digitalWrite(13, HIGH);
    else if (rx == 'b') digitalWrite(13, LOW);
    else if (rx == 'c') digitalWrite(12, HIGH);
    else if (rx == 'd') digitalWrite(12, LOW);
    else if (rx == 'e') digitalWrite(11, HIGH);
    else if (rx == 'f') digitalWrite(11, LOW);
  }

  int gas_value = digitalRead(MQPin);

  // DHT11 reading
  float humidity    = dht.readHumidity();
  float temperature = dht.readTemperature();
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    return;
  }
  float c = temperature;

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(c);
  Serial.println(" *C");

  lcd.clear();
  digitalWrite(buzzer, gas_value == HIGH ? HIGH : LOW);

  lcd.setCursor(0, 1);
  lcd.print(gas_value == HIGH ? "! GAS DETECTED !" : " SAFE - NO GAS");

  lcd.setCursor(1, 0);
  lcd.print(String(c, 1) + (char)223 + "C ");
  lcd.print(String(humidity, 1) + "%");

  delay(500);
}
