#ifndef PLAYER_OBJECT
#define PLAYER_OBJECT

#include "common.h"
#include "player.h"
#include "shooter.h"
#include "list.h"
#include "sprite.h"
#include "reader.h"

typedef struct {
  Sprite sprites;
  Object object;
  List shooters;
  Player player;
} PlayerObject;

void PLAYER_OBJECT_CreateByFile(PlayerObject *playerObject, char *filename);
void PLAYER_OBJECT_Update(PlayerObject *playerObject, int *shootSignal, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal);
void PLAYER_OBJECT_add_shooter(PlayerObject *playerObject, Shooter *shooter);

#endif
