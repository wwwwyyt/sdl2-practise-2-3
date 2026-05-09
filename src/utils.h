#ifndef UTILS_H
#define UTILS_H

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include "common.h"
#include "vector.h"

static inline double UTILS_rsqrt(double x) {
  return 1 / sqrt(x);
}

static inline double UTILS_vec2len(Vector2 *vec2) {
  if (!vec2) {
    return 0;
  }
  double dot = vec2->x * vec2->x + vec2->y * vec2->y;
  return dot * UTILS_rsqrt(dot);
}

static inline void UTILS_vec2norm(Vector2 *vec2, Vector2 *norm) {
  if (!vec2 || !norm) {
    return;
  }
  double len = UTILS_vec2len(vec2);
  norm->x = vec2->x / len;  norm->y = vec2->y / len;
}

static inline double UTILS_deg2rad(double deg) { return deg * M_PI / 180.0; }

#endif
