#include "stage.h"

void STAGE_CreateByFile(Stage *s, const char *filename) {
  if (filename == NULL) {
    puts("Invalid filename");
  }
  
  PLAYER_OBJECT_CreateByFile(&(s->pE), "scripts/player_object.txt");
  
  s->background = APP_loadTexture("gfx/grid.png");

  TEXT_LINE_CreateByFile(&(s->tline), "scripts/textline.txt");
  memset(&(s->tlineObject), 0, sizeof(Object));
  s->tlineObject.P.x = 160;
  s->tlineObject.P.y = 120;

  AUDIO_SOUND_CreateByFile(&(s->sounds), "scripts/audiosound.txt");

  AUDIO_MUSIC_CreateByFile(&(s->music), "scripts/audiomusic.txt");

  AUDIO_MUSIC_play(&(s->music));
}

void STAGE_Update(App *a, Stage *s) {

  APP_blit(s->background, 160, 120, NULL);

  PLAYER_OBJECT_Update(&(s->pE),
                       &(a->keyboard[a->input_A]),
                       &(a->keyboard[a->input_Up]),
                       &(a->keyboard[a->input_Down]),
                       &(a->keyboard[a->input_Left]),
                       &(a->keyboard[a->input_Right]));
  
  TEXT_LINE_Update(&(s->tline),
                   &(s->tlineObject),
                   &(a->keyboard[a->input_B]));

  AUDIO_SOUND_Update(&(s->sounds), &(a->keyboard[a->input_A]), 1);
}

void STAGE_Destroy(Stage *s) {
  TEXT_LINE_Destory(&(s->tline));
  AUDIO_SOUND_Destroy(&(s->sounds));
}

