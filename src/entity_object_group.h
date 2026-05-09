#ifndef ENTITY_OBJECT_GROUP_H
#define ENTITY_OBJECT_GROUP_H

#include "common.h"
#include "entity_object.h"

typedef struct {
  EntityObject *list;
  int *avaliable;
  size_t size;
} EntityObjectGroup;

void ENTITY_OBJECT_GROUP_Create(EntityObjectGroup *entityObjectGroup, size_t size);

void ENTITY_OBJECT_GROUP_Update(EntityObjectGroup *entityObjectGroup);

int ENTITY_OBJECT_GROUP_add(EntityObjectGroup *entityObjectGroup, EntityObject entityObject);

EntityObject *ENTITY_OBJECT_GROUP_findById(EntityObjectGroup *entityObjectGroup, int id);



#endif
