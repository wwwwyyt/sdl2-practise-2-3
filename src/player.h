#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"
#include "app.h"
#include "vector.h"
#include "object.h"

#define PLAYER_SPEED 5
#define PLAYER_HEALTH 1
#define PLAYER_TEXTURE_SIZE 32

typedef struct {
  Vector2 lastV;
  float speed, speed45;
  int up, down, left, right;
  int health;
} Player;

void PLAYER_Create(Player *player);
void PLAYER_Update(Player *player, Object *object, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal);
void PLAYER_setSpeed(Player *player, float speed);

#endif
