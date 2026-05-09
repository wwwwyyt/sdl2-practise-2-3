#ifndef SHOOTER_H
#define SHOOTER_H

#include "common.h"
#include "app.h"
#include "queue.h"
#include "vector.h"
#include "object.h"
#include "bullet.h"
#include "player.h"
#include "utils.h"

#define SHOOTER_BULLET_TEXTURE "gfx/bullet-00.png"
#define SHOOTER_SHOOT_INTERVAL 5
#define SHOOTER_MAX_BULLET_NUM 16
#define SHOOTER_FLYING_VX 0
#define SHOOTER_FLYING_VY -10

typedef struct {
  SDL_Texture *bulletTexture;
  Vector2 offset;
  Vector2 flyingV;
  Queue bullets;
  int bulletDamage;
  size_t bulletRadius;
  int timer;
  int shootInterval;
} Shooter;

void SHOOTER_Create(Shooter *shooter, int maxBulletNum);
void SHOOTER_Update(Shooter *shooter, Object *object, int *signal);

void SHOOTER_setOffset(Shooter *shooter, double offsetX, double offsetY);
void SHOOTER_setFlyingV(Shooter *shooter, double flyingVX, double flyingVY);
void SHOOTER_setFlyingV_deg(Shooter *shooter, double direction_deg, double speed);
void SHOOTER_setFlyingV_rad(Shooter *shooter, double direction_rad, double speed);
void SHOOTER_setShootInterval(Shooter *shooter, int shootInterval);
void SHOOTER_setBulletTexture(Shooter *shooter, SDL_Texture *bulletTexture);
void SHOOTER_setBulletTexturePath(Shooter *shooter, char *bulletTexturePath);
void SHOOTER_setBulletDamage(Shooter *shooter, int damage);
void SHOOTER_setBulletRadius(Shooter *shooter, size_t radius);

void SHOOTER_checkHit(Shooter *shooter, Object **group);

#endif
