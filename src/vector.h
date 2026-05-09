#ifndef VECTOR_H
#define VECTOR_H

#include "common.h"

typedef struct {
  double x, y;
} Vector2;

static inline int VEC2_add(Vector2 *s, Vector2 *t);
static inline int VEC2_sub(Vector2 *s, Vector2 *t);
static inline double VEC2_mul(Vector2 *s, Vector2 *t);
static inline int VEC2_set(Vector2 *v, const double x, const double y);

/*
Desc: Add the vector t to s. The result is in s.
Return -1 if there is an error.
*/
static inline int VEC2_add(Vector2 *s, Vector2 *t) {
  if (!s || !t) {
    SDL_SetError("Null ptr error!");
    return -1;
  }
  s->x += t->x;
  s->y += t->y;
  return 0;
}

/*
Desc: Sub the vector t to s. The result is in s.
Return -1 if there is an error.
*/
static inline int VEC2_sub(Vector2 *s, Vector2 *t) {
  if (!s || !t) {
    SDL_SetError("Null ptr error!");
    return -1;
  }
  s->x -= t->x;
  s->y -= t->y;
  return 0;
}

/*
Desc: Multiply the vector t to s. Return the result.
Return -1 if there is an error.
*/
static inline double VEC2_mul(Vector2 *s, Vector2 *t) {
  if (!s || !t) {
    SDL_SetError("Null ptr error!");
    return -1;
  }
  return s->x * t->x + s->y * t->y;
}

/*
Desc: Set value for a Vector2.
Return -1 if there is an error.
*/
static inline int VEC2_set(Vector2 *v, const double x, const double y) {
  if (!v) {
    SDL_SetError("Null ptr error!");
    return -1;
  }
  v->x = x;
  v->y = y;
  return 0;
}

#endif
