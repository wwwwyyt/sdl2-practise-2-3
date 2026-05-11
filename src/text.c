#include "text.h"

extern App app;
extern FontManager fm;

void FONT_M_CreateByFile(const char *filename) {
  memset(&fm, 0, sizeof(FontManager));

  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;

  // Load fonts
  line = READER_getline(&reader);
  fm.fontNum = (size_t)READER_strtol(line, 10);
  fm.fonts = (TTF_Font **)malloc(fm.fontNum * sizeof(TTF_Font *));
  for (int i = 0; i < fm.fontNum; ++i) {
    line = READER_getline(&reader);
    int ptsize = (int)READER_strtol(line, 10);

    line = READER_getline(&reader);
    fm.fonts[i] = APP_loadFont(line, ptsize);
  }

  READER_Destroy(&reader);
}

void FONT_M_Destroy(void) {
  for (int i = 0; i < fm.fontNum; ++i) {
    TTF_CloseFont(fm.fonts[i]);
    fm.fonts[i] = NULL;
  }
  free(fm.fonts);
  fm.fonts = NULL;
}

void TEXT_blit(TTF_Font *font, const char *text, SDL_Color color, int x, int y, void (*modifier)(SDL_Surface **)) {
  SDL_Surface *textSurface = TTF_RenderUTF8_Solid_Wrapped(font, text, color, 0);
  if (modifier) {
    modifier(&textSurface);
  }
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(app.renderer, textSurface);
  APP_blit(textTexture, x, y);
  SDL_FreeSurface(textSurface);
}

void TEXT_LINE_CreateByFile(Textline *tline, const char *filename) {
  memset(tline, 0, sizeof(Textline));

  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;

  line = READER_getline(&reader);
  tline->bufSize = (size_t)READER_strtol(line, 10);
  tline->buf = (char *)calloc(tline->bufSize, sizeof(char));
  tline->buf2 = (char *)calloc(tline->bufSize, sizeof(char));

  line = READER_getline(&reader);
  READER_Create(&(tline->scriptReader), line);

  line = READER_getline(&reader);
  tline->color.r = (Uint32)READER_strtol(line, 10);
  line = READER_getline(&reader);
  tline->color.g = (Uint32)READER_strtol(line, 10);
  line = READER_getline(&reader);
  tline->color.b = (Uint32)READER_strtol(line, 10);
  line = READER_getline(&reader);
  tline->color.a = (Uint32)READER_strtol(line, 10);

  line = READER_getline(&reader);
  tline->effect = (TEXT_effect)READER_strtol(line, 10);
  
  line = READER_getline(&reader);
  tline->font = (int)READER_strtol(line, 10);

  line = READER_getline(&reader);
  tline->tickPerChar = (int)READER_strtol(line, 10);

  READER_Destroy(&reader);
}

static void updateText(Textline *tline) {
  char *line = READER_getline(&(tline->scriptReader));
  if (line) {
    line[tline->bufSize - 1] = '\0';
    strcpy(tline->buf, line);
    tline->charNum = strlen(tline->buf);
    tline->bufidx = 0;
    memset(tline->buf2, 0, tline->bufSize);
  }
}

static void effect_immediate(Textline *tline, int *next) {
  // next-signal trigger
  if (*next == 1 && tline->lastnext == 0) {  // negative edge
    updateText(tline);
    tline->buf[tline->bufSize - 1] = '\0';
    strcpy(tline->buf2, tline->buf);
  }
  // always
  // Do nothing
}

static void effect_typewriter(Textline *tline, int *next) {
  // next-signal trigger
  if (*next == 1 && tline->lastnext == 0) {  // negative edge
    if (tline->displaying) {
      tline->buf[tline->bufSize - 1] = '\0';
      strcpy(tline->buf2, tline->buf);
      tline->displaying = false;
    } else  {
      updateText(tline);
      tline->displaying = true;
    }
  }
  // always
  if (tline->displaying) {
    if (tline->bufidx == tline->charNum) {
      tline->displaying = false;
      tline->bufidx = 0;
    }
    if (tline->timer == 0) {
      tline->buf2[tline->bufidx] = tline->buf[tline->bufidx];
      tline->bufidx = tline->bufidx + 1;
    }
    (tline->timer) = (tline->timer + 1) % tline->tickPerChar;
  }  
}

void TEXT_LINE_Update(Textline *tline, Object *object, int *next) {
  // effects
  switch (tline->effect) {
  case TEXT_EFFECT_IMMEDIATE:
    effect_immediate(tline, next);
    break;
  case TEXT_EFFECT_TYPEWRITER:
    effect_typewriter(tline, next);
    break;
  default: break;
  }

  // blit
  TEXT_blit(fm.fonts[tline->font], tline->buf2, tline->color, object->P.x, object->P.y, NULL);

  // save last next-signal
  tline->lastnext = *next;
}

void TEXT_LINE_Destory(Textline *tline) {
  free(tline->buf);
  free(tline->buf2);

  READER_Destroy(&(tline->scriptReader));
}
