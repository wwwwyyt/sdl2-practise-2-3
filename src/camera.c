#include "camera.h"

void CAMERA_Create(Camera *camera) {
  memset(camera, 0, sizeof(Camera));

  VEC2_set(&(camera->velocity), CAMERA_DEFAULT_VELOCITY_X, CAMERA_DEFAULT_VELOCITY_Y);
}

void CAMERA_Update(Camera *camera, Object *object) {
  VEC2_add(&(camera->position), &(camera->velocity));
  VEC2_sub(&(object->P), &(camera->position));
}

void CAMERA_setVelocity(Camera *camera, double X, double Y) {
  VEC2_set(&(camera->velocity), X, Y);
}
