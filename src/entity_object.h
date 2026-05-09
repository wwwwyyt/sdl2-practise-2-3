#ifndef ENTITY_OBJECT_H
#define ENTITY_OBJECT_H

#include "common.h"
#include "entity.h"
#include "shooter.h"
#include "sprite.h"

typedef struct {
  int id;
  Sprite sprites;
  Shooter *shooters;
  size_t shooterNum;
  Entity entity;
  Object object;
} EntityObject;

void ENTITY_OBJECT_CreateByFile(EntityObject *entityObject, char *filename);
void ENTITY_OBJECT_Update(EntityObject *entityObject);

#endif
