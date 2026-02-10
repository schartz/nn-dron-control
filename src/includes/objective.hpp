#pragma once

#include <cstdint>
#include <vector>
struct Objective {
  uint32_t target_id;
  float time_in;
  float time_out;
  float points;

  Objective() : target_id(0), time_in(0.f), time_out(0.f), points(0.f) {}

  void reset() {
    target_id = 0;
    time_in = 0.f;
    time_out = 0.f;
    points = 0.f;
  }

  template <typename T> const T &getTarget(const std::vector<T> &targets) { return targets[target_id]; }

  template <typename T> void nextTarget(const std::vector<T> &targets) {
    target_id = (target_id + 1) % targets.size();
    time_in = 0.f;
    time_out = 0.f;
  }
};
