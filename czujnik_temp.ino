#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);


const int PIN_NTC = A0;       
const float R_FIXED = 10000.0; 
const float BETA = 3950.0;     
const float T0 = 298.15;       
const float R0 = 10000.0;      

void setup() {
  lcd.init();          
  lcd.backlight();    
  lcd.setCursor(0, 0);
  lcd.print("Temperatura:");
}

void loop() {
  int adcValue = analogRead(PIN_NTC); 
  float voltage = adcValue * 5.0 / 1023.0;
  float rNTC = R_FIXED * (5.0 / voltage - 1.0); 

 
  float tempK = 1.0 / (1.0/T0 + (1.0/BETA) * log(rNTC / R0));
  float tempC = tempK - 273.15; 

  lcd.setCursor(0, 1);
  lcd.print("                "); 
  lcd.setCursor(0, 1);
  lcd.print(tempC, 1); 
  lcd.print((char)223); 
  lcd.print("C");

  delay(500); 
}
