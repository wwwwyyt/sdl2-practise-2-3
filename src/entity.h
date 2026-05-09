#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"
#include "app.h"
#include "vector.h"
#include "object.h"

#define ENTITY_HEALTH 1

typedef struct {
  int health;
  Vector2 direction;
  int timer;
} Entity;

void ENTITY_Create(Entity *entity);
void ENTITY_Update(Entity *entity, Object *object, SDL_Texture *sprite);

void ENTITY_setDirection(Entity *entity, double X, double Y);
void ENTITY_setHealth(Entity *entity, int health);

#endif
