
#pragma once
#include "esphome.h"
#include <array>

namespace rain_stats {

  // Sum over the last `window_minutes` ending at `current_idx` (wraps midnight)
  inline uint32_t sum_window(const std::array<uint16_t, 1440> &bins,
                             int current_idx,
                             int window_minutes) {
    if (window_minutes <= 0) return 0;
    uint32_t sum = 0;
    for (int i = 0; i < window_minutes; ++i) {
      int idx = current_idx - i;
      if (idx < 0) idx += 1440;
      sum += bins[idx];
    }
    return sum;
  }

  // Sum from midnight up to current minute
  inline uint32_t sum_since_midnight(const std::array<uint16_t, 1440> &bins,
                                     int current_idx) {
    uint32_t sum = 0;
    for (int i = 0; i <= current_idx; ++i) sum += bins[i];
    return sum;
  }

  // Increment the bin for the given minute (saturates at 65535)
  inline void increment_bin(std::array<uint16_t, 1440> &bins, int idx) {
    if (idx < 0 || idx >= 1440) return;
    uint32_t v = bins[idx];
    if (v < 65535) bins[idx] = static_cast<uint16_t>(v + 1);
  }

}  // namespace rain_stats
