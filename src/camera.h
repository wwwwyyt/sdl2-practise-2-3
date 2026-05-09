#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"
#include "vector.h"
#include "object.h"

#define CAMERA_DEFAULT_VELOCITY_X 0
#define CAMERA_DEFAULT_VELOCITY_Y -0.0008

typedef struct {
  Vector2 position;
  Vector2 velocity;
} Camera;

void CAMERA_Create(Camera *camera);
void CAMERA_Update(Camera *camera, Object *object);

void CAMERA_setVelocity(Camera *camera, double X, double Y);

#endif
