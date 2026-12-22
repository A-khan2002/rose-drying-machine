// Automatic rose / flower dryer: warm-up, drying until the air is dry, cool-down.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include "config.h"
#include "dryer_logic.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
DHT dht(PIN_DHT, DHT22);
Dryer dryer;
const char *const NAMES[] = {"READY", "WARM UP", "DRYING", "COOLING", "DONE", "FAULT"};
float lastTemp = NAN, lastRh = NAN;
uint8_t dhtMisses = 0;

void readChamber() {                     // tolerate a few missed DHT22 readings
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t) || isnan(h)) { if (++dhtMisses >= 5) lastTemp = lastRh = NAN; }
  else { dhtMisses = 0; lastTemp = t; lastRh = h; }
}

void setup() {
  digitalWrite(PIN_HEATER, LOW);
  pinMode(PIN_HEATER, OUTPUT);
  pinMode(PIN_FAN, OUTPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  dryer.set.outletLimit = OUTLET_LIMIT;
  dryer.set.chamberLimit = CHAMBER_LIMIT;
  Serial.begin(9600);
  Serial.println(F("minutes,stage,temp,humidity,outlet,heater"));
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.print(F("Rose dryer"));
  for (uint8_t i = 0; i < 5 && isnan(lastTemp); i++) { delay(2200); readChamber(); }
}

void loop() {
  static bool wasPressed = false;
  static unsigned long last = millis(), pressedAt = 0;
  bool pressed = digitalRead(PIN_BUTTON) == LOW;
  if (pressed && !wasPressed && millis() - pressedAt > 300) {
    pressedAt = millis();
    if (dryer.stage == Stage::WarmUp || dryer.stage == Stage::Dry) dryer.stop(); else dryer.start();
  }
  wasPressed = pressed;

  if (millis() - last < 2500) return;    // DHT22 allows one reading per 2 s
  unsigned long dt = millis() - last;
  last = millis();
  readChamber();
  float outlet = ntcCelsius(analogRead(PIN_NTC));
  DryerOutput out = dryer.update({lastTemp, lastRh, outlet, digitalRead(PIN_DOOR) == LOW}, dt);
  digitalWrite(PIN_HEATER, out.heater);
  analogWrite(PIN_FAN, out.fan);
  static bool beep = false;
  beep = !beep;
  digitalWrite(PIN_BUZZ, beep && (dryer.stage == Stage::Fault || dryer.stage == Stage::Done));

  char a[8], b[8], line[17];
  lcd.setCursor(0, 0);
  if (dryer.stage == Stage::Fault) snprintf(line, sizeof line, "%-16s", dryer.reason);
  else snprintf(line, sizeof line, "%-10s%4lum ", NAMES[(int)dryer.stage], dryer.minutesInStage());
  lcd.print(line);
  dtostrf(lastTemp, 4, 1, a); dtostrf(lastRh, 4, 1, b);
  snprintf(line, sizeof line, "%sC %s%% %s", a, b, out.heater ? "HEAT" : "    ");
  lcd.setCursor(0, 1);
  lcd.print(line);

  Serial.print(millis() / 60000UL); Serial.print(',');
  Serial.print(NAMES[(int)dryer.stage]); Serial.print(',');
  Serial.print(lastTemp); Serial.print(','); Serial.print(lastRh); Serial.print(',');
  Serial.print(outlet); Serial.print(','); Serial.println(out.heater);
}
