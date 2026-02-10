#pragma once

#include "number_generator.hpp"
#include <algorithm>
#include <cstdint>
#include <vector>
struct SelectionWheel {
  const uint64_t population_size;
  std::vector<float> fitness_acc;
  uint64_t current_index;

  SelectionWheel(const uint64_t pop_size)
      : population_size(pop_size), fitness_acc(population_size + 1), current_index(0) {
    fitness_acc[0] = 0.0f;
  }

  void reset() { current_index = 1; }

  void addFitnessScore(float score) {
    fitness_acc[current_index + 1] = fitness_acc[current_index] + score;
    ++current_index;
  }

  template <typename T> void addFitnessScore(std::vector<T> population) {
    reset();
    const uint64_t count = std::min(population_size, static_cast<uint64_t>(population.size()));
    for (uint64_t i(0); i < count; ++i) {
      addFitnessScore(population[i].fitness);
    }
  }

  int64_t pickTest(float value) {
    for (uint64_t i = 1; i < population_size + 1; ++i) {
      if (fitness_acc[i] > value) {
        return i - 1;
      }
    }
    return population_size - 1;
  }

  template <typename T> const T &pick(const std::vector<T> &population) {
    const float pick_value = NumberGenerator<>::getInstance().getUnder(fitness_acc.back());
    uint64_t picked_idx = pickTest(pick_value);
    return population[picked_idx];
  }
};
