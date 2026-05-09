#include "stage.h"

void STAGE_CreateByFile(Stage *s, const char *filename) {
  if (filename == NULL) {
    puts("Invalid filename");
  }
  
  PLAYER_OBJECT_CreateByFile(&(s->pE), "scripts/player_object.txt");
  
  s->background = APP_loadTexture("gfx/grid.png");
}

void STAGE_Update(App *a, Stage *s) {

  APP_blit(s->background, 160, 120);

  PLAYER_OBJECT_Update(&(s->pE),
                       &(a->keyboard[a->input_A]),
                       &(a->keyboard[a->input_Up]),
                       &(a->keyboard[a->input_Down]),
                       &(a->keyboard[a->input_Left]),
                       &(a->keyboard[a->input_Right]));
}

void STAGE_Destroy(Stage *stage) {
  
}

