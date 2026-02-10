// logic that creates the new generation.

#pragma once

#include "dna_utils.hpp"
#include "double_buffer.hpp"
#include "selection_wheel.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
const float population_elite_ratio = 0.05f;

template <typename T> struct Selector {
  const uint32_t population_size;
  const uint32_t elites_count;
  DoubleObject<std::vector<T>> population;
  SelectionWheel wheel;
  uint32_t generation;

  Selector(const uint32_t agents_count)
      : population(agents_count), population_size(agents_count), generation(0),
        elites_count(static_cast<uint32_t>(agents_count * population_elite_ratio)), wheel(agents_count) {}

  void nextGeneration() {

    // step1. sort current population by fitness (best first)
    std::vector<T> &current_units = population.getCurrent();
    std::sort(current_units.begin(), current_units.end(),
              [&](const T &a1, const T &a2) { return a1.fitness > a2.fitness; });
    std::cout << "Generation: " << generation << " Best fitness: " << current_units[0].fitness << std::endl;
    std::vector<T> &next_units = population.getLast();
    wheel.addFitnessScore(current_units);

    // step2. keep elites (the best uint will live forever, untill beaten by some other unit)
    for (uint32_t i = 0; i < elites_count; ++i) {
      next_units[i] = current_units[i];
    }

    // mutate, breed the rest
    for (uint32_t i = elites_count; i < population_size; ++i) {
      const T &parent1 = wheel.pick(current_units);
      const T &parent2 = wheel.pick(current_units);

      // better parents --> less mutation to children generations neede --> lower values for mutation probability
      const float mutation_probability = 1.f / sqrt(parent1.fitness + parent2.fitness + 1.f);
      if (parent1.dna == parent2.dna) {
        next_units[i].loadDNA(DnaUtils::evolve<float>(parent1.dna, mutation_probability, mutation_probability));
      } else {
        next_units[i].loadDNA(DnaUtils::makeChild<float>(parent1.dna, parent2.dna, mutation_probability));
      }
    }

    population.swap();
    ++generation;
  }

  std::vector<T> &getCurrentPopulation() { return population.getCurrent(); }
};
