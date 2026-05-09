#include "player.h"

static inline void moveUp(Player *player, Object *object);
static inline void moveUpRight(Player *player, Object *object);
static inline void moveRight(Player *player, Object *object);
static inline void moveDownRight(Player *player, Object *object);
static inline void moveDown(Player *player, Object *object);
static inline void moveDownLeft(Player *player, Object *object);
static inline void moveLeft(Player *player, Object *object);
static inline void moveUpLeft(Player *player, Object *object);
static inline void doPlayerInput(Player *player, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal);
static inline void clamp(Object *object, int radius, int x, int y, int w, int h);

static void move8dir(Player *player, Object *object);

void PLAYER_Create(Player *player) {
  memset(player, 0, sizeof(Player));
  player->speed = PLAYER_SPEED;
  player->speed45 = player->speed / sqrt(2);
  player->health = PLAYER_HEALTH;
}

void PLAYER_Update(Player *player, Object *object, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal) {
  doPlayerInput(player, upSignal, downSignal, leftSignal, rightSignal);
  move8dir(player, object);
}

void PLAYER_setSpeed(Player *player, float speed) {
  player->speed = speed;
  player->speed45 = speed / sqrt(2);
}

static inline void doPlayerInput(Player *player, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal) {
  player->up = *upSignal;
  player->down = *downSignal;
  player->left = *leftSignal;
  player->right = *rightSignal;
}

static void move8dir(Player *player, Object *object) {
  // 8 dir movement
  if (!player->right && !player->left && !player->down && player->up) {
    // Up
    moveUp(player, object);
  }
  else if (player->right && !player->left && !player->down && player->up) {
    // Up Right
    moveUpRight(player, object);
  }
  else if (player->right && !player->left && !player->down && !player->up) {
    // Right
    moveRight(player, object);
  }
  else if (player->right && !player->left && player->down && !player->up) {
    // Down Right
    moveDownRight(player, object);
  }
  else if (!player->right && !player->left && player->down && !player->up) {
    // Down
    moveDown(player, object);
  }
  else if (!player->right && player->left && player->down && !player->up) {
    // Down Left
    moveDownLeft(player, object);
  }
  else if (!player->right && player->left && !player->down && !player->up) {
    // Left
    moveLeft(player, object);
  }
  else if (!player->right && player->left && !player->down && player->up) {
    // Up Left
    moveUpLeft(player, object);
  }
  else {
    // Keep velocity
    VEC2_set(&(object->V), player->lastV.x, player->lastV.y);
  }

  // Clamp
  clamp(object, PLAYER_TEXTURE_SIZE / 2, 0, 0, APP_SCREEN_WIDTH, APP_SCREEN_HEIGHT);
  // printf("player: %.2lf %.2lf %ld\n", object->P.x, object->P.y, object->radius);

  // Move
  if (player->right || player->left || player->down || player->up) {
    VEC2_add(&(object->P), &(object->V));
  }
}

static inline void clamp(Object *object, int radius, int x, int y, int w, int h) {
  if (object->P.y - radius < y && object->V.y < 0) {
    object->V.y = 0;
  }
  if (object->P.y + radius > h && object->V.y > 0) {
    object->V.y = 0;
  }
  if (object->P.x - radius < x && object->V.x < 0) {
    object->V.x = 0;
  }
  if (object->P.x + radius > w && object->V.x > 0) {
    object->V.x = 0;
  }
}

static inline void moveUp(Player *player, Object *object) {
  VEC2_set(&(object->V), 0, -player->speed);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveUpRight(Player *player, Object *object) {
  VEC2_set(&(object->V), player->speed45, -player->speed45);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveRight(Player *player, Object *object) {
  VEC2_set(&(object->V), player->speed, 0);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveDownRight(Player *player, Object *object) {
  VEC2_set(&(object->V), player->speed45, player->speed45);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveDown(Player *player, Object *object) {
  VEC2_set(&(object->V), 0, player->speed);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveDownLeft(Player *player, Object *object) {
  VEC2_set(&(object->V), -player->speed45, player->speed45);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveLeft(Player *player, Object *object) {
  VEC2_set(&(object->V), -player->speed, 0);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
static inline void moveUpLeft(Player *player, Object *object) {
  VEC2_set(&(object->V), -player->speed45, -player->speed45);
  VEC2_set(&(player->lastV), object->V.x, object->V.y);
}
