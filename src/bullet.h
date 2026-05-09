#ifndef BULLET_H
#define BULLET_H

#include "common.h"
#include "app.h"
#include "vector.h"
#include "player.h"
#include "object.h"

#define BULLET_HEALTH 2
#define BULLET_DAMAGE 1
#define BULLET_RADIUS 5

typedef struct {
  Vector2 P;
  Vector2 V;
  int health;
  int damage;
  size_t radius;
} Bullet;

void BULLET_Create(Bullet *bullet);
void BULLET_Update(Bullet *bullet, Object *object, Vector2 offset, Vector2 flyingV);
void BULLET_setV(Bullet *bullet, double x, double y);
void BULLET_setDamage(Bullet *bullet, int damage);
void BULLET_setRadius(Bullet *bullet, size_t radius);

void BULLET_onHit(Bullet *bullet);

#endif
