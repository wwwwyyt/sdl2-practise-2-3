#ifndef SPRITE_H
#define SPRITE_H

#include "common.h"
#include "app.h"
#include "object.h"
#include "reader.h"

typedef struct {
  SDL_Texture **frames;
  size_t frameCnt;
  Uint32 timer;
  int tickPerFrame;             /* One tick is 1/60 s */
  bool loop;
} Sprite;

void SPRITE_CreateByFile(Sprite *sprite, const char *filename);
void SPRITE_Update(Sprite *sprite, Object *object, Uint32 time);

#endif
