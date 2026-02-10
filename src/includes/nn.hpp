#include <cmath>
#include <cstdint>
#include <vector>
struct Layer {
  std::vector<std::vector<float>> weights;
  std::vector<float> values;
  std::vector<float> bias;

  Layer(const uint64_t neurons_count, const uint64_t previous_count)
      : weights(neurons_count), values(neurons_count), bias(neurons_count) {
    for (std::vector<float> &w : weights) {
      w.resize(previous_count);
    }
  }

  uint64_t getNeuronsCount() const { return bias.empty() ? 0 : bias.size(); }
  uint64_t getWeightsCount() const { return weights.empty() ? 0 : weights.front().size(); }

  void process(const std::vector<float> &inputs) {
    const uint64_t neurons_count = bias.size();
    const uint64_t inputs_count = inputs.size();
    for (uint64_t i(0); i < neurons_count; ++i) {
      float result = bias[i];
      for (uint64_t j(0); j < inputs_count; ++j) {
        result += weights[i][j] * inputs[j];
      }
      values[i] = std::tanh(4.0f * result);
    }
  }
};

struct Network {
  uint64_t input_size;
  std::vector<Layer> layers;
  std::vector<float> last_input;

  Network(const std::vector<uint64_t> &layer_sizes) : input_size(layer_sizes[0]), last_input(input_size) {
    for (uint64_t i(1); i < layer_sizes.size(); ++i) {
      if (!layers.empty())
        layers.emplace_back(layer_sizes[i], layers.back().getNeuronsCount());
      else
        layers.emplace_back(layer_sizes[i], input_size);
    }
  }

  const std::vector<float> &execute(const std::vector<float> &input) {
    last_input = input;
    if (input.size() == input_size) {
      layers.front().process(input);
      for (uint64_t i(1); i < layers.size(); ++i) {
        layers[i].process(layers[i - 1].values);
      }
    }
    return layers.back().values;
  }

  static uint64_t getParametersCount(const std::vector<uint64_t> &layer_sizes) {
    uint64_t count = 0;
    for (uint64_t i(1); i < layer_sizes.size(); ++i) {
      count += layer_sizes[i] * (1 + layer_sizes[i - 1]);
    }

    return count;
  }
};
