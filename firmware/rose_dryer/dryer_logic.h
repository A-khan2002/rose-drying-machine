// Drying programme and safety rules, tested on a PC.
#pragma once
#include <math.h>

enum class Stage { Idle, WarmUp, Dry, Cool, Done, Fault };

struct DryerInput { float temp, rh, outlet; bool doorClosed; };
struct DryerOutput { bool heater; int fan; };       // fan 0..255

struct DryerSettings {
  float warmTemp = 36, dryTemp = 42;                // gentle heat keeps the petal colour
  float targetRh = 22;                              // chamber air this dry = petals are done
  unsigned long warmMin = 45, minDryMin = 90, maxDryMin = 480, coolMin = 15;
  float outletLimit = 70, chamberLimit = 55;
};

class Dryer {
 public:
  DryerSettings set;
  Stage stage = Stage::Idle;
  const char *reason = "";

  void start() { if (stage != Stage::Fault) go(Stage::WarmUp); }
  void stop() { if (stage != Stage::Fault) go(heated() ? Stage::Cool : Stage::Idle); }
  unsigned long minutesInStage() const { return elapsedMs_ / 60000UL; }

  DryerOutput update(const DryerInput &in, unsigned long dtMs) {
    if (stage != Stage::Fault && isnan(in.outlet)) fail("OUTLET SENSOR");
    if (stage != Stage::Fault && isnan(in.temp)) fail("DHT22 SENSOR");
    if (stage != Stage::Fault && (in.outlet > set.outletLimit || in.temp > set.chamberLimit)) fail("TOO HOT");
    if (stage == Stage::Fault) { heater_ = false; return {false, 255}; }

    if (!in.doorClosed) { heater_ = false; return {false, 0}; }   // paused, timer waits
    elapsedMs_ += dtMs;
    unsigned long m = minutesInStage();
    if (stage == Stage::WarmUp && m >= set.warmMin) go(Stage::Dry);
    else if (stage == Stage::Dry && ((m >= set.minDryMin && in.rh <= set.targetRh) || m >= set.maxDryMin)) go(Stage::Cool);
    else if (stage == Stage::Cool && m >= set.coolMin) go(Stage::Done);

    if (!heated()) { heater_ = false; return {false, stage == Stage::Cool ? 255 : 0}; }
    float target = stage == Stage::WarmUp ? set.warmTemp : set.dryTemp;
    if (in.temp >= target) heater_ = false;
    else if (in.temp <= target - 1.0f) heater_ = true;
    return {heater_, stage == Stage::WarmUp ? 170 : 220};         // heater never runs without air
  }

 private:
  unsigned long elapsedMs_ = 0;
  bool heater_ = false;
  bool heated() const { return stage == Stage::WarmUp || stage == Stage::Dry; }
  void go(Stage s) { stage = s; elapsedMs_ = 0; }
  void fail(const char *why) { reason = why; go(Stage::Fault); }
};

// 10k NTC to GND, 10k to supply, B = 3950. NAN when open or shorted.
inline float ntcCelsius(int adc) {
  if (adc < 10 || adc > 1013) return NAN;
  float r = 10000.0f * adc / (1023.0f - adc);
  return 1.0f / (1.0f / 298.15f + logf(r / 10000.0f) / 3950.0f) - 273.15f;
}
