#ifndef STAGE_H
#define STAGE_H

#include "common.h"
#include "app.h"
#include "player_object.h"
#include "text.h"
#include "audio.h"

/* It's a stage for test a STG. */

/* This struct should contain all the data a game would use */
typedef struct {
  PlayerObject pE;
  SDL_Texture *background;
  Textline tline;
  Object tlineObject;
  AudioSound sounds;
  AudioMusic music;
} Stage;

/* A Stage should only contain these three functions */
void STAGE_CreateByFile(Stage *stage, const char *filename);
void STAGE_Update(App *app, Stage *stage);
void STAGE_Destroy(Stage *stage);

#endif
