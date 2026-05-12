#ifndef TEXT_H
#define TEXT_H

#include "common.h"
#include "app.h"
#include "object.h"

typedef enum {
  TEXT_EFFECT_IMMEDIATE,                    /* Display text immediately. */
  TEXT_EFFECT_TYPEWRITER,                 /* Display text like typewriter. Each character displays immediately. */
} TextEffect;

typedef enum {
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_LEFT,
  TEXT_ALIGN_RIGHT,
} TextAlign;

typedef struct {
  size_t fontNum;               /* Keep unchanged */
  TTF_Font **fonts;             /* Keep unchanged */
} FontManager;

typedef struct {
  wchar_t *buf, *buf2;  
  size_t bufSize;               /* Text buffer size (Byte). Should not be modified */
  size_t maxCharCnt;            /* Max char count */
  size_t charCnt;               /* Valid char count in buf1 */
  int charidx;                  /* Should not be modified */  
  Reader scriptReader;
  int timer;                    /* Should not be modified */
  
  SDL_Color color;              /* Color of text */
  TextEffect effect;            /* Display effect */
  int font;                     /* Text font idx */
  int tickPerChar;              /* Text display speed */
  int lastnext;                 /* Save the last next-signal */
  bool displaying;          /* The flag of Textline displaying text */
  TextAlign align;          /* Text align choice */
} Textline;

void FONT_M_CreateByFile(const char *filename);
void FONT_M_Destroy(void);

void TEXT_blit(TTF_Font *font,
               const char *text,
               SDL_Color color,
               int x, int y,
               void (*surface_modifier)(SDL_Surface **),
               void (*blit_modifier)(SDL_Rect *dstrect));

void TEXT_LINE_CreateByFile(Textline *tline, const char *filename);
void TEXT_LINE_Update(Textline *tline, Object *object, int *next);
void TEXT_LINE_Destory(Textline *tline);
wchar_t *TEXT_towcs(const char *utf8str);
char *TEXT_tombs(const wchar_t *wcstr);

#endif
