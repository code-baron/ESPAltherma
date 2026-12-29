#pragma once
#include <stdint.h>

// Pure policy. The caller supplies debounced X10A power, UTC seconds and
// local calendar dates (consecutive day numbers) for completed outages.
namespace evu {
struct Window {
  int64_t start = 0, end = 0; // UTC, zero means no prediction
  bool valid() const { return start > 0 && end > start; }
};

enum class Power { Unknown, Present, Absent };
enum class State { Unknown, Learning, Normal, ShutdownSoon, MissedShutdown,
                   UnexpectedLoss, ExpectedLoss, RestartSoon, Overdue, Starting, Offline };
struct Settings {
  unsigned beforeOff = 10, beforeOn = 5, grace = 5;
};
struct Status {
  State state = State::Unknown;
  int runtime = -1, lockout = -1; // -1 publishes as unknown, never as zero
};

inline int minutesLeft(int64_t seconds) {
  return seconds <= 0 ? 0 : int((seconds + 59) / 60);
}

// Retain the predicted window through an actual loss until power returns.
// After restoration supply the following window. The caller determines
// startup grace and data freshness from monotonic time, not the forecast.
inline Status evaluate(int64_t now, Power power, bool fresh, bool starting,
                       int64_t lostAt, Window w, Settings cfg = {}) {
  Status s;
  if (power == Power::Unknown) return s;
  const bool timed = now > 0 && w.valid();
  if (power == Power::Present) {
    s.lockout = 0;
    s.state = State::Learning;
    if (timed && now < w.start) {
      s.runtime = minutesLeft(w.start - now);
      s.state = unsigned(s.runtime) <= cfg.beforeOff ? State::ShutdownSoon : State::Normal;
    } else if (timed) s.state = State::MissedShutdown;
    if (!fresh) s.state = starting ? State::Starting : State::Offline;
    return s;
  }
  s.runtime = 0;
  s.state = State::UnexpectedLoss;
  if (!timed || lostAt <= 0 || lostAt > now || lostAt >= w.end ||
      lostAt < w.start - 300 || lostAt > w.start + 300) return s;
  if (now >= w.end) {
    s.state = now - w.end >= 60LL * cfg.grace ? State::Overdue : State::ExpectedLoss;
    return s; // end passed, remaining time unknown, power still absent
  }
  s.lockout = minutesLeft(w.end - now);
  s.state = unsigned(s.lockout) <= cfg.beforeOn ? State::RestartSoon : State::ExpectedLoss;
  return s;
}

struct Event {
  int32_t day;
  int minute, duration; // local start minute and elapsed minutes
};
struct Slot {
  int minute = -1, duration = 0, days = 0;
};

// Experimental daily model. Query once per candidate in recent completed
// events. Require three separate dates in the previous four calendar days.
// UTC conversion, deduplication of nearby slots and persistence belong to
// the scheduler. Ignore events with incomplete observations.
inline Slot estimate(const Event *events, unsigned count, int32_t today, Event candidate) {
  Slot s;
  if (!events || candidate.minute < 0 || candidate.minute >= 1440 ||
      candidate.duration < 1 || candidate.duration > 1440) return s;
  int starts[4] = {}, lengths[4] = {};
  for (unsigned i = 0; i < count; ++i) {
    const Event &e = events[i];
    int64_t age = int64_t(today) - e.day;
    if (age < 1 || age > 4 || e.minute < 0 || e.minute >= 1440 ||
        e.duration < 1 || e.duration > 1440) continue;
    int delta = e.minute - candidate.minute;
    if (delta > 720) delta -= 1440;
    if (delta < -720) delta += 1440;
    int diff = e.duration - candidate.duration;
    if (delta < -5 || delta > 5 || diff < -5 || diff > 5) continue;
    starts[age-1] = candidate.minute + delta;
    lengths[age-1] = e.duration;
  }
  int sum = 0, duration = 0;
  for (int i = 0; i < 4; ++i) if (lengths[i]) {
    ++s.days;
    sum += starts[i];
    duration += lengths[i];
  }
  if (s.days >= 3) {
    s.minute = ((sum + 1440 * s.days + s.days / 2) / s.days) % 1440;
    s.duration = (duration + s.days / 2) / s.days;
  }
  return s;
}
}
