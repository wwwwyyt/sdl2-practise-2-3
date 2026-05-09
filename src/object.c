#include "object.h"

void OBJECT_Create(Object *object) {
  memset(object, 0, sizeof(Object));
}

void OBJECT_setP(Object *o, double X, double Y) {
  if (!o) return;
  VEC2_set(&(o->P), X, Y);
}

void OBJECT_setV(Object *o, double X, double Y) {
  if (!o) return;
  VEC2_set(&(o->V), X, Y);
}

void OBJECT_set_radius(Object *o, size_t radius) {
  if (!o) return;
  o->radius = radius;
}
