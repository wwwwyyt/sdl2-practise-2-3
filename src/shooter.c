#include "shooter.h"

void SHOOTER_Create(Shooter *shooter, int maxBulletNum) {
  memset(shooter, 0, sizeof(Shooter));
  shooter->bulletTexture = APP_loadTexture(SHOOTER_BULLET_TEXTURE);

  QUE_CreateQueue(&(shooter->bullets), maxBulletNum);
  shooter->shootInterval = SHOOTER_SHOOT_INTERVAL;
  shooter->bulletDamage = BULLET_DAMAGE;
  shooter->bulletRadius = BULLET_RADIUS;
}

void SHOOTER_Update(Shooter *shooter, Object *object, int *signal) {
  if (!shooter || !object) {
    printf("SHOOTER_Update: shooter or object or signal is null.\n");
  }
  
  shooter->timer = (shooter->timer + 1) % shooter->shootInterval;

  if (*signal && !shooter->timer) {
    Bullet *newBullet = (Bullet *)malloc(sizeof(Bullet));
    // create bullet
    BULLET_Create(newBullet);
    BULLET_setDamage(newBullet, shooter->bulletDamage);
    BULLET_setRadius(newBullet, shooter->bulletRadius);
    // end create bullet
    QUE_push(&(shooter->bullets), newBullet);
  }

  for (size_t i = 0; i < shooter->bullets.size; ++i) {
    Bullet *bullet = (Bullet *)shooter->bullets.q[i];

    if (!bullet) continue;

    BULLET_Update(bullet, object, shooter->offset, shooter->flyingV);
    if (bullet->health > 0) {
      if (!shooter->bulletTexture) printf("SHOOTER_Update: bullet has no texture.\n");
      APP_blit(shooter->bulletTexture, bullet->P.x, bullet->P.y, NULL);
    }
  }
  
  Bullet *oldestBullet = (Bullet *)(shooter->bullets).q[(shooter->bullets).tail];
  while (oldestBullet && !oldestBullet->health) {
    QUE_pop(&(shooter->bullets));
    free(oldestBullet);
    oldestBullet = (Bullet *)(shooter->bullets).q[(shooter->bullets).tail];
  }
  
}

void SHOOTER_setOffset(Shooter *shooter, double offsetX, double offsetY) {
  VEC2_set(&(shooter->offset), offsetX, offsetY);
}

void SHOOTER_setFlyingV(Shooter *shooter, double flyingVX, double flyingVY) {
  VEC2_set(&(shooter->offset), flyingVX, flyingVY);
}

void SHOOTER_setFlyingV_deg(Shooter *shooter, double direction_deg, double speed) {
  double X = speed * sin(UTILS_deg2rad(direction_deg));
  double Y = speed * cos(UTILS_deg2rad(direction_deg));
  VEC2_set(&(shooter->flyingV), X, Y);
}

void SHOOTER_setFlyingV_rad(Shooter *shooter, double direction_rad, double speed) {
  double X = speed * sin(direction_rad);
  double Y = speed * cos(direction_rad);
  VEC2_set(&(shooter->flyingV), X, Y);
}

void SHOOTER_setShootInterval(Shooter *shooter, int shootInterval) {
  shooter->shootInterval = shootInterval;
}

void SHOOTER_setBulletTexture(Shooter *shooter, SDL_Texture *bulletTexture) {
  shooter->bulletTexture = bulletTexture;
}

void SHOOTER_setBulletTexturePath(Shooter *shooter, char *bulletTexturePath) {
  shooter->bulletTexture = APP_loadTexture(bulletTexturePath);
}

void SHOOTER_setBulletDamage(Shooter *shooter, int damage) {
  shooter->bulletDamage = damage;
}

void SHOOTER_setBulletRadius(Shooter *shooter, size_t radius) {
  shooter->bulletRadius = radius;
}

void SHOOTER_checkHit(Shooter *shooter, Object **group) {
  if (!shooter || !group) return;
  Queue *bullets = &(shooter->bullets);
  for (int i = 0; i < bullets->size; ++i) {
    Bullet *b = bullets->q[i];
    if (!b) continue;
    for (int j = 0; group[j] != NULL; ++j) {
      Object *e = group[j];
//   if (!e->health) continue;
      Vector2 dst; dst.x = b->P.x - e->P.x; dst.y = b->P.y - e->P.y;
      if (UTILS_vec2len(&dst) < e->radius) {
//	OBJECT_decHealth(e, b->damage);
	BULLET_onHit(b);
      }
    }
  }
}
