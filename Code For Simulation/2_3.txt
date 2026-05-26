#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcdTemp(0x20, 16, 2);  
LiquidCrystal_I2C lcdGas(0x27, 16, 2);   

#define MQPin A0
#define buzzer 7  

void setup() {
  Serial.begin(9600);
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(11, OUTPUT);

  lcdTemp.init();
  lcdTemp.backlight();
  lcdGas.init();
  lcdGas.backlight();
  pinMode(MQPin, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

  lcdGas.setCursor(4, 0);
  lcdGas.print("GAS");
  lcdGas.setCursor(3, 1);
  lcdGas.print("DETECTOR");

  delay(1000);
  lcdGas.clear();
  lcdTemp.clear();
}

void loop() {
  if (Serial.available()) {
    char rx = Serial.read();

    if (rx == 'a') {
      digitalWrite(13, HIGH);
    } else if (rx == 'b') {
      digitalWrite(13, LOW);
    } else if (rx == 'c') {
      digitalWrite(12, HIGH);
    } else if (rx == 'd') {
      digitalWrite(12, LOW);
    } else if (rx == 'e') {
      digitalWrite(11, HIGH);
    } else if (rx == 'f') {
      digitalWrite(11, LOW);
    }
  }

  int gas_value = digitalRead(MQPin);  
  float c = analogRead(A1) * 5.0 / 1023.0 * 100.0;  
  float f = c * 9.0 / 5.0 + 32.0;

  lcdGas.clear();
  digitalWrite(buzzer, gas_value == HIGH ? HIGH : LOW);  

  lcdGas.setCursor(1, 0);
  lcdGas.print(gas_value == HIGH ? "!! GAS ALERT !!" : "STATUS:");
  lcdGas.setCursor(3, 1);
  lcdGas.print(gas_value == HIGH ? "DETECTED" : "SAFE - NO GAS");

  lcdTemp.clear();
  lcdTemp.setCursor(0, 0);
  lcdTemp.print("Temperature");
  lcdTemp.setCursor(0, 1);
  lcdTemp.print(String(c, 1) + (char)223 + "C (" + String(f, 1) + (char)223 + "F)");

  delay(300);
}
