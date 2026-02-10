// Helper for double-buffered population lists (Current Gen vs Next Gen).

#pragma once

#include <cstdint>
template <typename T> struct DoubleObject {
  template <typename... Args> DoubleObject(Args &&...args) : current_buffer(0) {
    buffers[0] = T(args...);
    buffers[1] = T(args...);
  }

  void swap() { current_buffer = !current_buffer; }
  T &getCurrent() { return buffers[current_buffer]; }
  T &getLast() { return buffers[!current_buffer]; }

  uint8_t current_buffer;
  T buffers[2];
};
