// Rose dryer pin map - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_DHT    = 2;    // DHT22 inside the drying chamber
constexpr uint8_t PIN_DOOR   = 3;    // door switch to GND (closed door = LOW)
constexpr uint8_t PIN_BUTTON = 4;    // start / stop button to GND
constexpr uint8_t PIN_HEATER = 5;    // heater relay or SSR (active HIGH)
constexpr uint8_t PIN_FAN    = 6;    // fan MOSFET gate, 12 V fan (PWM)
constexpr uint8_t PIN_BUZZ   = 7;
constexpr uint8_t PIN_NTC    = A0;   // 10k NTC at the heater outlet, 10k to 5V
// 16x2 I2C LCD: SDA = A4, SCL = A5
constexpr uint8_t LCD_ADDRESS = 0x27;

constexpr float OUTLET_LIMIT  = 70.0f;   // heater outlet cut-off, deg C
constexpr float CHAMBER_LIMIT = 55.0f;   // chamber alarm, deg C
