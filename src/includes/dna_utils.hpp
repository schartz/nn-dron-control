#pragma once

#include "dna.hpp"
#include "number_generator.hpp"
#include <cstdint>
struct DnaUtils {
  static DNA crossover(const DNA &dna1, const DNA &dna2, const uint64_t cross_point) {
    const uint64_t code_size = dna1.code.size();
    DNA result(code_size * 8);

    for (uint64_t i = 0; i < cross_point; ++i)
      result.code[i] = dna1.code[i];
    for (uint64_t i = cross_point; i < code_size; ++i)
      result.code[i] = dna2.code[i];
    return result;
  }

  template <typename T> static DNA makeChild(const DNA &dna1, const DNA &dna2, const float mutation_probability) {
    const uint64_t point1 = getIntUnderNonReset(as<uint32_t>(dna1.getBytesCount()));
    DNA child_dna = crossover(dna1, dna2, point1);

    // mutate weights slightly
    const uint64_t element_count = dna1.getElementsCount<T>();
    for (uint64_t i(element_count); i--;) {

      // multiply dna values by something close to 1.0.
      const float distribution = 1.f + NumberGenerator<>::getInstance().get(mutation_probability);
      child_dna.set(i, child_dna.get<float>(i) * distribution);
    }
  }

  template <typename T> static DNA evolve(const DNA &dna, float mutation_probability, float range) {
    DNA child_dna = dna;
    const uint64_t element_count = dna.getElementsCount<T>();
    for (uint64_t i(element_count); i--;) {
      if (NumberGenerator<>::getInstance().getUnder(1.f) < mutation_probability) {
        const T value = dna.get<T>(i);
        const T random_offset = NumberGenerator<>::getInstance().get(range * MAX_RANGE);
        child_dna.set(i, value + random_offset);
      }
    }

    return child_dna;
  }
};
