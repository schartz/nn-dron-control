#pragma once
#include "dna.hpp"
#include <cstdint>

struct Unit {
  DNA dna;
  float fitness;
  bool alive;

  Unit(const uint64_t dna_bits_count) : dna(dna_bits_count), fitness(0.f), alive(true) {}

  virtual void onUpdateDNA() = 0;

  void loadDNA(const DNA &new_dna) {
    fitness = 0.f;
    dna = new_dna;
    onUpdateDNA();
  }
};
