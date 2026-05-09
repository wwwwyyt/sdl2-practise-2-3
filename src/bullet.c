#include "bullet.h"

static inline int isInWindow(Bullet *bullet) {
  return ( bullet->P.y < 0 || bullet->P.y > APP_SCREEN_HEIGHT || bullet->P.x < 0 || bullet->P.x > APP_SCREEN_WIDTH );
}

void BULLET_Create(Bullet *bullet) {
  memset(bullet, 0, sizeof(Bullet));
  bullet->health = BULLET_HEALTH;
  bullet->damage = BULLET_DAMAGE;
  bullet->radius = BULLET_RADIUS;
}

void BULLET_Update(Bullet *bullet, Object *object, Vector2 offset, Vector2 flyingV) {
  if (!bullet || !object) {
    printf("BULLET_Update: bullet or object is null.\n");
  }

  // when the bullet is created (health == 2), init it's velocity
  if (bullet->health == 2) {
    VEC2_set(&(bullet->P), object->P.x + offset.x, object->P.y + offset.y);
    VEC2_set(&(bullet->V), flyingV.x, flyingV.y);
    bullet->health--;  // set the health to 1
  }

  // when the bullet is out of screen, set it's health to 0
  // so other program can destroy it
  if (bullet->health > 0 && isInWindow(bullet) ) {
    bullet->health = 0;
  }

  VEC2_add(&(bullet->P), &(bullet->V));
}

void BULLET_setV(Bullet *bullet, double x, double y) {
  VEC2_set(&(bullet->V), x, y);
}

void BULLET_setDamage(Bullet *bullet, int damage) {
  bullet->damage = damage;
}

void BULLET_onHit(Bullet *bullet) {
  bullet->health = 0;
}

void BULLET_setRadius(Bullet *bullet, size_t radius) {
  bullet->radius = radius;
}
