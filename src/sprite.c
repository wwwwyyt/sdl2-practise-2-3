#include "sprite.h"

void SPRITE_CreateByFile(Sprite *sprite, const char *filename) {
  memset(sprite, 0, sizeof(Sprite));

  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;

  line = READER_getline(&reader);
  sprite->frameCnt = (size_t)READER_strtol(line, 10);

  sprite->frames = (SDL_Texture **)malloc(sprite->frameCnt * sizeof(SDL_Texture *));
  for (int i = 0; i < sprite->frameCnt; ++i) {
    line = READER_getline(&reader);
    sprite->frames[i] = APP_loadTexture(line);
  }

  line = READER_getline(&reader);
  sprite->tickPerFrame = (Uint32)READER_strtol(line, 10);

  line = READER_getline(&reader);
  sprite->loop = (bool)READER_strtol(line, 10);
  
  READER_Destroy(&reader);
}

void SPRITE_Update(Sprite *sprite, Object *object) {
  if (sprite->timer == sprite->tickPerFrame) {
    if (sprite->loop) {
      // loop
      sprite->frameIdx = (sprite->frameIdx + 1) % sprite->frameCnt;
    } else {
      // no loop
      if (sprite->frameIdx < sprite->frameCnt - 1) {
        sprite->frameIdx = sprite->frameIdx + 1;         
      }
    }
    sprite->timer = 0;
  }
  APP_blit(sprite->frames[sprite->frameIdx], object->P.x, object->P.y, NULL);  
  (sprite->timer)++;
}
