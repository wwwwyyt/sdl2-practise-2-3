#ifndef OBJECT_H
#define OBJECT_H

#include "common.h"
#include "vector.h"

typedef struct {
  Vector2 P;
  Vector2 V;
  size_t radius;
} Object;

void OBJECT_Create(Object *object);
void OBJECT_setP(Object *object, double X, double Y);
void OBJECT_setV(Object *object, double X, double Y);
void OBJECT_set_radius(Object *object, size_t radius);

#endif
