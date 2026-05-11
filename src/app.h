#ifndef APP_H
#define APP_H

#include "common.h"
#include "reader.h"
#include "vector.h"

#define APP_SCREEN_WIDTH  320
#define APP_SCREEN_HEIGHT 240
#define APP_WINDOW_TITLE "P2"

#define APP_DEBUG 1

typedef struct {
  SDL_Renderer *renderer;
  SDL_Window *window;
  int keyboard[SDL_NUM_SCANCODES];
  double scale;
  Vector2 offset;
  Uint32 time;                     /* Increase every frame */

  // Settings
  char *windowTitle;
  int windowX, windowY, windowW, windowH;
  Uint32 windowFlags;
  int input_A, input_B, input_L, input_R, input_Start, input_Select, input_Up, input_Down, input_Left, input_Right;
  SDL_Color backgroundColor;
} App;

void APP_Create(void);
void APP_CreateByFile(const char *filename);

void APP_updateTime(void);

void APP_prepareScene(void);
void APP_presentScene(void);

SDL_Texture * APP_loadTexture(const char *filename);
void APP_blit(SDL_Texture *texture, int x, int y, void (*modifier)(SDL_Rect *dstrect));

TTF_Font * APP_loadFont(const char *filename, int ptsize);

void APP_doInput(void);

void APP_cleanup(void);

void APP_capFrameRate(long *then, float *remainder);

#endif
