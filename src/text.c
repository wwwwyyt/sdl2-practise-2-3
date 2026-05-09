#include "text.h"

extern TextManager tm;

static TextDispBuf tdb2;

static void pre_display(void) {
  // Clean TextDispBuf
  free(tdb2.buf);
  free(tdb2.buf2);
  
  // Store current TextDispBuf
  memcpy(&tdb2, &(tm.tdb), sizeof(TextDispBuf));

  // Copy text to new memory
  int textlen = strlen(tm.tdb.buf);
  tdb2.buf = (char *)malloc((textlen + 1) * sizeof(char));
  strcpy(tdb2.buf, tm.tdb.buf);
  tdb2.buf2 = (char *)malloc((textlen + 1) * sizeof(char));
  memset(tdb2.buf2, 0, (textlen + 1) * sizeof(char));

  tm.status = TM_STATUS_DISP;
}

static void typewriter(SDL_Renderer *renderer) {
  if (tdb2.frame == tdb2.framePerChar) {
    tdb2.frame = 0;

    tdb2.buf2[tdb2.bufidx] = tdb2.buf[tdb2.bufidx];
    tdb2.bufidx += 1;
  }
  TEXT_blit(tm.fonts[tdb2.font], renderer, tdb2.buf2, tdb2.color, tdb2.pos.x, tdb2.pos.y);  
  tdb2.frame += 1;
}

static void display(SDL_Renderer *renderer) { 
  switch (tm.tdb.effect) {
  case TM_EFFECTS_IMMEDIATE:               /* Display text immediately with current TextDispBuf */
    TEXT_blit(tm.fonts[tm.tdb.font], renderer, tm.tdb.buf, tm.tdb.color, tm.tdb.pos.x, tm.tdb.pos.y);
    break;
  case TM_EFFECTS_TYPEWRITER_1:
    typewriter(renderer);
    break;
  case TM_EFFECTS_TYPEWRITER_2:
    /* TODO */
    break;
  case TM_EFFECTS_FADE_IN:
    /* TODO */    
    break;
  default: break;
  }
}

void TEXT_CreateByFile(char *filename) {
  memset(&tm, 0, sizeof(TextManager));
  memset(&tdb2, 0, sizeof(TextDispBuf));

  Reader reader;
  READER_Create(&reader, filename);
  char **lines = READER_readlines(&reader);
  int i = 0;

  // Create fonts
  tm.fontNum = (size_t)READER_strtol(lines[i++], 10);
  tm.fonts = (TTF_Font **)malloc(tm.fontNum * sizeof(TTF_Font *));
  for (int j = 0; j < tm.fontNum; ++j) {
    char *fontPath = lines[i++];
    int ptsize = (int)READER_strtol(lines[i++], 10);
    tm.fonts[j] = APP_loadFont(fontPath, ptsize);
  }

  READER_Destroy(&reader);
}

void TEXT_Update(App *app) {
  switch (tm.status) {
  case TM_STATUS_PRE_DISP:
    pre_display();
  case TM_STATUS_DISP:    
    display(app->renderer);
    break;
  default: break;
  }
}

void TEXT_display(const char *text) {
  free(tm.tdb.buf);
  tm.tdb.buf = (char *)malloc((strlen(text) + 1) * sizeof(char));
  strcpy(tm.tdb.buf, text);
  
  tm.status = TM_STATUS_PRE_DISP;
}

void TEXT_blit(TTF_Font *font, SDL_Renderer *renderer, char *text, SDL_Color color, int x, int y) {
  SDL_Surface *textSurface = TTF_RenderUTF8_Solid_Wrapped(font, text, color, 0);
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
  APP_blit(textTexture, x, y);
  SDL_FreeSurface(textSurface);
}

void TEXT_set_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
  tm.tdb.color.r = r;
  tm.tdb.color.g = g;
  tm.tdb.color.b = b;
  tm.tdb.color.a = a;
}

void TEXT_set_pos(double x, double y) {
  VEC2_set(&(tm.tdb.pos), x, y);
}

void TEXT_set_effect(int effect) {
  tm.tdb.effect = effect;
}

void TEXT_set_font(int font) {
  tm.tdb.font = font;
}

void TEXT_set_speed(int framePerChar) {
  tm.tdb.framePerChar = framePerChar;
}

void TEXT_set_duration(int duration) {
  tm.tdb.duration = duration;
}

void TEXT_Destroy(void) {
  for (int i = 0; i < tm.fontNum; ++i) {
    TTF_CloseFont(tm.fonts[i]);
    tm.fonts[i] = NULL;
  }
  free(tm.fonts);
  tm.fonts = NULL;
}
