#include "number_generator.hpp"
#include <cstdint>
#include <cstring>
#include <vector>
constexpr float MAX_RANGE = 10.f;
struct DNA {
  using byte = uint8_t;
  std::vector<byte> code;

  DNA(const uint64_t bits_count) : code(bits_count / 8u + bool(bits_count % 8 && bits_count > 8)) {}

  template <typename T> uint64_t getElementsCount() const { return code.size() / sizeof(T); }

  template <typename T> void initialize(const float range) {
    const uint64_t element_count = getElementsCount<T>();
    for (uint64_t i(element_count); i--;) {
      const T value = NumberGenerator<>::getInstance().get(range);
      set(i, value);
    }
  }

  template <typename T> T get(const uint64_t offset) const {
    T result;
    const uint64_t dna_offset = offset * sizeof(T);
    memcpy(&result, &code[dna_offset], sizeof(T));
    return result;
  }

  template <typename T> void set(const uint64_t offset, const T &value) {
    const float checked_value = clamp(-MAX_RANGE, MAX_RANGE, value);
    const uint64_t dna_offset = offset * sizeof(T);
    memcpy(&code[dna_offset], &value, sizeof(T));
  }

  uint64_t getBytesCount() const { return code.size(); }

  bool operator==(const DNA &other) const { return code == other.code; }
};
