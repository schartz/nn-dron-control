#pragma once

#include <memory>
#include <random>
template <typename T = void> struct NumberGenerator {
  std::uniform_real_distribution<float> distribution;
  std::mt19937 gen;
  static std::unique_ptr<NumberGenerator> _instance;

  NumberGenerator(bool random_seed = true) : distribution(-1.f, 1.f) {
    if (random_seed) {
      std::random_device rd;
      gen = std::mt19937(rd());
    } else {
      gen = std::mt19937(0);
    }
  }

  float get(float range = 1.f) { return range * distribution(gen); }

  float getUnder(float max_value) { return (distribution(gen) + 1.f) * 0.5f * max_value; }

  static NumberGenerator &getInstance() { return *_instance; }
  static void initialize() { _instance = std::make_unique<NumberGenerator>(true); }
};

template <typename T> std::unique_ptr<NumberGenerator<T>> NumberGenerator<T>::_instance;
