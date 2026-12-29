#include "evu.h"
#include <cassert>
#include <cstdio>
using namespace evu;
int main() {
  const Event data[] = {{1,690,60},{1,690,60},{2,689,59},{3,691,61},
                        {1,1050,60},{2,1050,60},{3,1050,60},{3,500,40}};
  auto slot = [&](int day, int n) { return estimate(data,8,day,data[n]); };
  assert(slot(3,0).minute == -1); // duplicate day
  assert(slot(4,0).minute == 690 && slot(4,0).duration == 60);
  assert(slot(4,4).minute == 1050 && slot(4,4).days == 3);
  assert(slot(4,7).minute == -1 && slot(6,0).minute == -1);
  Event midnight[] = {{1,1439,60},{2,0,60},{3,1,60}};
  assert(estimate(midnight,3,4,midnight[1]).minute == 0);
  Window w; w.start = 100000; w.end = 103600;
  auto read = [&](int t, bool on, Settings cfg) {
    return evaluate(w.start+t,on?Power::Present:Power::Absent,true,false,w.start,w,cfg);
  };
  Settings cfg;
  assert(read(-601,true,cfg).runtime == 11 && read(-601,true,cfg).state==State::Normal);
  assert(read(-600,true,cfg).state == State::ShutdownSoon);
  assert(read(-1,true,cfg).runtime == 1);
  assert(read(0,true,cfg).state == State::MissedShutdown && read(0,true,cfg).runtime == -1);
  assert(read(0,false,cfg).lockout == 60 && read(0,false,cfg).runtime == 0);
  assert(read(3299,false,cfg).state == State::ExpectedLoss);
  assert(read(3300,false,cfg).state == State::RestartSoon);
  assert(read(3600,false,cfg).lockout == -1);
  assert(read(3899,false,cfg).state == State::ExpectedLoss);
  assert(read(3900,false,cfg).state == State::Overdue);
  cfg.beforeOff = cfg.beforeOn = 0;
  assert(read(-1,true,cfg).state == State::Normal);
  assert(read(3599,false,cfg).state == State::ExpectedLoss);
  assert(evaluate(0,Power::Unknown,false,false,0,w).runtime == -1);
  assert(evaluate(0,Power::Present,true,false,0,w).state == State::Learning);
  assert(evaluate(100000,Power::Absent,false,false,99000,w).state == State::UnexpectedLoss);
  Window next; next.start = 121600; next.end = 125200;
  assert(evaluate(w.end,Power::Present,false,true,0,next).state == State::Starting);
  assert(evaluate(w.end,Power::Present,false,false,0,next).state == State::Offline);
  assert(evaluate(w.end,Power::Present,true,false,0,next).runtime == 300);
  puts("EVU policy tests passed");
}
