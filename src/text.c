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

void TEXT_blit(TTF_Font *font, const char *text, SDL_Color color, int x, int y, void (*surface_modifier)(SDL_Surface **), void (*blit_modifier)(SDL_Rect *dstrect)) {
  SDL_Surface *textSurface = TTF_RenderUTF8_Solid_Wrapped(font, text, color, 0);
  if (surface_modifier) {
    surface_modifier(&textSurface);
  }
  SDL_Texture *textTexture = SDL_CreateTextureFromSurface(app.renderer, textSurface);
  APP_blit(textTexture, x, y, blit_modifier);
  SDL_FreeSurface(textSurface);
}

char *TEXT_tombs(const wchar_t *wcstr) {
  size_t mblen = wcstombs(NULL, wcstr, 0); // Get required byte length
  char *utf8out = malloc(mblen + 1);  
  wcstombs(utf8out, wcstr, mblen + 1);
  return utf8out;
}

wchar_t *TEXT_towcs(const char *utf8str) {
  size_t widelen = mbstowcs(NULL, utf8str, 0);
  if (widelen == (size_t)-1) {  
    perror("mbstowcs failed");
    return NULL;
  }
  wchar_t *widestr = malloc((widelen + 1) * sizeof(wchar_t));
  mbstowcs(widestr, utf8str, widelen + 1);
  return widestr;
}

void TEXT_LINE_CreateByFile(Textline *tline, const char *filename) {
  memset(tline, 0, sizeof(Textline));

  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;

  line = READER_getline(&reader);
  tline->maxCharCnt = (size_t)READER_strtol(line, 10);
  tline->buf = (wchar_t *)calloc(tline->maxCharCnt, sizeof(wchar_t));
  tline->buf2 = (wchar_t *)calloc(tline->maxCharCnt, sizeof(wchar_t));
  tline->bufSize = tline->maxCharCnt * sizeof(wchar_t);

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
  tline->effect = (TextEffect)READER_strtol(line, 10);

  line = READER_getline(&reader);
  tline->align = (TextAlign)READER_strtol(line, 10);
  
  line = READER_getline(&reader);
  tline->font = (int)READER_strtol(line, 10);

  line = READER_getline(&reader);
  tline->tickPerChar = (int)READER_strtol(line, 10);

  READER_Destroy(&reader);
}

static void updateText(Textline *tline) {
  char *line = READER_getline(&(tline->scriptReader));
  if (line) {
    wchar_t *wline = TEXT_towcs(line);
    size_t wlineSize = wcslen(wline) * sizeof(wchar_t);
    size_t len = tline->bufSize < wlineSize ? tline->bufSize : wlineSize;
    memset(tline->buf, 0, tline->bufSize);
    memcpy(tline->buf, wline, len);
    tline->charCnt = wcslen(tline->buf);
    tline->charidx = 0;
    memset(tline->buf2, 0, tline->bufSize);
    free(wline);
  }
}

static void effect_immediate(Textline *tline, int *next) {
  // next-signal trigger
  if (*next == 1 && tline->lastnext == 0) {  // negative edge
    updateText(tline);
    memcpy(tline->buf2, tline->buf, tline->bufSize);
  }
  // always
  // Do nothing
}

static void effect_typewriter(Textline *tline, int *next) {
  // next-signal trigger
  if (*next == 1 && tline->lastnext == 0) {  // negative edge
    if (tline->displaying) {
      memcpy(tline->buf2, tline->buf, tline->bufSize);
      tline->displaying = false;
    } else  {
      updateText(tline);
      tline->displaying = true;
    }
  }
  // always
  if (tline->displaying) {
    if (tline->charidx == tline->charCnt) {
      tline->displaying = false;
      tline->charidx = 0;
    }
    if (tline->timer == 0) {
      tline->buf2[tline->charidx] = tline->buf[tline->charidx];
      tline->charidx = tline->charidx + 1;
    }
    (tline->timer) = (tline->timer + 1) % tline->tickPerChar;
  }  
}

static void alignleft_mod(SDL_Rect *dstrect) {
  dstrect->x += dstrect->w / 2;
}

static void alignright_mod(SDL_Rect *dstrect) {
  dstrect->x -= dstrect->w / 2;
}

static void(*textAlignMods[])(SDL_Rect *dstrect) = {
  NULL,
  alignleft_mod,
  alignright_mod
};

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
  char *line = TEXT_tombs(tline->buf2);
  TEXT_blit(fm.fonts[tline->font],
            line,
            tline->color,
            object->P.x, object->P.y,
            NULL,
            textAlignMods[tline->align]);
  free(line);

  // save last next-signal
  tline->lastnext = *next;
}

void TEXT_LINE_Destory(Textline *tline) {
  free(tline->buf);
  free(tline->buf2);

  READER_Destroy(&(tline->scriptReader));
}
