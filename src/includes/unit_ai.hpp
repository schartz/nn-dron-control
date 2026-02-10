#pragma once
#include "nn.hpp"
#include "unit.hpp"
#include <cstdint>
#include <vector>

struct AiUnit : public Unit {
  Network network;

  void updateNetwork() {
    uint64_t idx = 0;
    for (Layer &layer : network.layers) {
      const uint64_t neurons_count = layer.getNeuronsCount();
      for (uint64_t i(0); i < neurons_count; ++i) {
        layer.bias[i] = dna.get<float>(idx++);
      }

      for (uint64_t i(0); i < neurons_count; ++i) {
        const uint64_t weights_count = layer.getWeightsCount();
        for (uint64_t j(0); j < weights_count; ++j) {
          layer.weights[i][j] = dna.get<float>(idx++);
        }
      }
    }
  }

  void execute(const std::vector<float> &inputs) {
    const std::vector<float> &outputs = network.execute(inputs);
    process(outputs);
  }

  void onUpdateDNA() { updateNetwork(); }

  AiUnit(const std::vector<uint64_t> &network_architecture)
      : Unit(Network::getParametersCount(network_architecture) * 32), network(network_architecture) {
    dna.initialize<float>(1.f);
    updateNetwork();
  }

  virtual void process(const std::vector<float> &outputs) = 0;
};
