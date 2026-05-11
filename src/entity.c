#include "entity.h"

void ENTITY_Create(Entity *entity) {
  memset(entity, 0, sizeof(Entity));

  entity->health = ENTITY_HEALTH;
}

void ENTITY_Update(Entity *entity, Object *object, SDL_Texture *sprite) {
  APP_blit(sprite, object->P.x, object->P.y, NULL);
  VEC2_add(&(object->P), &(entity->direction));
}

void ENTITY_setDirection(Entity *entity, double X, double Y) {
  VEC2_set(&(entity->direction), X, Y);
}
					  
void ENTITY_setHealth(Entity *entity, int health) {
  entity->health = health;
}
