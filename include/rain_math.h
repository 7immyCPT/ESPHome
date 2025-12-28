
// include/rain_math.h
#pragma once
#include <cmath>
#include <cstdint>

namespace rainmath {

// Compute mm-per-tip from tip volume (ml) and radius (mm)
// radius_mm = (catchment_radius_mm > 0) ? catchment_radius_mm : catchment_diameter_mm/2
inline float mm_per_tip_from_ml_and_radius(float tip_ml, float radius_mm) {
  if (!(std::isfinite(tip_ml)) || !(std::isfinite(radius_mm)) || tip_ml <= 0.0f || radius_mm <= 0.0f) {
    return NAN;
  }
  // Convert mm -> cm, area (π r^2), height_cm = volume_cm3 / area_cm2, convert cm -> mm.
  const float r_cm = radius_mm / 10.0f;
  const float area_cm2 = 3.14159265f * r_cm * r_cm;
  const float height_cm = tip_ml / area_cm2;      // cm of rain per tip
  return height_cm * 10.0f;                       // mm
}

// Sum tips in a rolling window (minutes_back) from minute_bins around current index.
// minute_bins is a std::array<uint16_t,1440>, current_idx is 0..1439.
inline uint32_t sum_tips_rolling(const uint16_t* bins, int current_idx, int minutes_back) {
  if (current_idx < 0 || current_idx >= 1440 || minutes_back <= 0) return 0;
  uint32_t total = 0;
  for (int i = 0; i < minutes_back; ++i) {
    int idx = current_idx - i;
    if (idx < 0) idx += 1440;
    total += bins[idx];
  }
  return total;
}

// Sum tips today (from minute 0..current_idx)
inline uint32_t sum_tips_today(const uint16_t* bins, int current_idx) {
  if (current_idx < 0 || current_idx >= 1440) return 0;
  uint32_t total = 0;
  for (int i = 0; i <= current_idx; ++i) total += bins[i];
  return total;
}

} // namespace rainmath
