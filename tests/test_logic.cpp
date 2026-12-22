// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include <cstring>
#include "../firmware/rose_dryer/dryer_logic.h"
constexpr unsigned long MIN = 60000UL;
int main() {
  Dryer d;
  DryerInput in = {25, 60, 30, true};
  assert(!d.update(in, MIN).heater);                  // idle: cold
  d.start();
  DryerOutput o = d.update(in, 1000);
  assert(o.heater && o.fan > 0);
  in.doorClosed = false; assert(!d.update(in, MIN).heater); in.doorClosed = true;
  for (int i = 0; i < 46; i++) d.update(in, MIN);
  assert(d.stage == Stage::Dry);
  in.temp = 43; assert(!d.update(in, MIN).heater);
  in.temp = 40; assert(d.update(in, MIN).heater);
  in.rh = 20;
  for (int i = 0; i < 80; i++) d.update(in, MIN);
  assert(d.stage == Stage::Dry);                      // minimum time not finished yet
  for (int i = 0; i < 15; i++) d.update(in, MIN);
  assert(d.stage == Stage::Cool && !d.update(in, MIN).heater);
  for (int i = 0; i < 16; i++) d.update(in, MIN);
  assert(d.stage == Stage::Done);

  Dryer hot; hot.start();
  DryerInput h = {40, 50, 71, true};
  o = hot.update(h, 1000); assert(!o.heater && o.fan == 255 && !strcmp(hot.reason, "TOO HOT"));
  h.outlet = 30; hot.start(); assert(!hot.update(h, 1000).heater);   // fault stays latched
  Dryer broken; broken.start();
  assert(!broken.update({NAN, NAN, 30, true}, 1000).heater);
  NEAR(ntcCelsius(512), 25, 0.2);
  assert(std::isnan(ntcCelsius(0)) && std::isnan(ntcCelsius(1023)));
  assert(ntcCelsius(200) > 50);
  puts("dryer: all tests passed");
}
