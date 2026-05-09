#ifndef TEXT_H
#define TEXT_H

#include "common.h"
#include "app.h"
#include "queue.h"
#include "vector.h"

enum TM_status {
  TM_STATUS_IDLE,                         /* Do nothing */
  TM_STATUS_PRE_DISP,                     /* Prepare to display text */
  TM_STATUS_DISP,                         /* Display text */
  TM_STATUS_AFTER_DISP                    /* After display text */
};

typedef enum TM_status TM_status;

enum TM_effects {
  TM_EFFECTS_IMMEDIATE,                    /* Display text immediately. */
  TM_EFFECTS_TYPEWRITER_1,                 /* Display text like typewriter. Each character displays immediately. */
  TM_EFFECTS_TYPEWRITER_2,                 /* Display text like typewriter. Each character displays with fade-in. */
  TM_EFFECTS_FADE_IN                       /* Display text with fade-in. */
};


typedef struct {
  char *buf, *buf2;             /* buf2 in TextManager should keep unused */
  int frame;                    /* Should not be modified */
  int bufidx;                   /* Should not be modified */
  
  SDL_Color color;              /* Color of text */
  Vector2 pos;                  /* Position of text center */
  int effect;                   /* Display effect */
  int duration;                 /* Display duration */
  int font;                     /* Text font */
  int framePerChar;             /* Text display speed */
  int bufsize;                  /* Text buffer size */
} TextDispBuf;                  /* Stored data which a displaying text needs */

typedef TextDispBuf TextBox;

typedef struct {
  size_t fontNum;               /* Keep unchanged */
  TTF_Font **fonts;             /* Keep unchanged */
  TM_status status;             /* Should not be modified */

  TextDispBuf tdb;
} TextManager;

void TEXT_CreateByFile(char *filename);
void TEXT_Update(App *app);
void TEXT_Destroy(void);

void TEXT_blit(TTF_Font *font, SDL_Renderer *renderer, char *text, SDL_Color color, int x, int y);
void TEXT_display(const char *text);

void TEXT_set_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
void TEXT_set_pos(double x, double y);
void TEXT_set_effect(int effect);
void TEXT_set_font(int font);
void TEXT_set_duration(int duration);
void TEXT_set_speed(int framePerChar);

#endif
