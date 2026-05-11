#ifndef TEXT_H
#define TEXT_H

#include "common.h"
#include "app.h"
#include "object.h"

typedef enum {
  TEXT_EFFECT_IMMEDIATE,                    /* Display text immediately. */
  TEXT_EFFECT_TYPEWRITER,                 /* Display text like typewriter. Each character displays immediately. */
} TEXT_effect;

typedef struct {
  size_t fontNum;               /* Keep unchanged */
  TTF_Font **fonts;             /* Keep unchanged */
} FontManager;

typedef struct {
  char *buf, *buf2;
  size_t bufSize;               /* Text buffer size. Should not be modified */
  size_t charNum;               /* Valid char num in buf1 */
  int bufidx;                   /* Should not be modified */  
  Reader scriptReader;
  int timer;                    /* Should not be modified */
  
  SDL_Color color;              /* Color of text */
  TEXT_effect effect;           /* Display effect */
  int font;                     /* Text font idx */
  int tickPerChar;              /* Text display speed */
  int lastnext;                 /* Save the last next-signal */
  bool displaying;          /* The flag of Textline displaying text */
} Textline;

void FONT_M_CreateByFile(const char *filename);
void FONT_M_Destroy(void);

void TEXT_blit(TTF_Font *font, const char *text, SDL_Color color, int x, int y, void (*modifier)(SDL_Surface **));

void TEXT_LINE_CreateByFile(Textline *tline, const char *filename);
void TEXT_LINE_Update(Textline *tline, Object *object, int *next);
void TEXT_LINE_Destory(Textline *tline);

#endif
