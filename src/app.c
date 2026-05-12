#include "app.h"

extern App app;

static void init(void) {
  Uint32 rendererFlags = SDL_RENDERER_ACCELERATED;

  // Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    printf("SDL could not be initialized!\n"
           "SDL_Error: %s\n", SDL_GetError());
  }

  // Create window
  app.window = SDL_CreateWindow(app.windowTitle,
				app.windowX,
				app.windowY,
			        app.windowW,
				app.windowH,
				app.windowFlags);
  if (!app.window) {
    printf("Could not create window: %s\n", SDL_GetError());
  }

  // Set scale & offset
  int w, h;
  SDL_GetWindowSize(app.window, &w, &h);
  printf("WindowSize: %d, %d\n", w, h);
  double scaleX = (double)w / APP_SCREEN_WIDTH;
  double scaleY = (double)h / APP_SCREEN_HEIGHT;
  app.scale = scaleY < scaleX ? scaleY : scaleX;
  double offsetX = (double)(w - app.scale * APP_SCREEN_WIDTH) / 2;
  double offsetY = (double)(h - app.scale * APP_SCREEN_HEIGHT) / 2;
  app.offset.x = scaleY < scaleX ? offsetX : 0;
  app.offset.y = scaleX < scaleY ? offsetY : 0;
  printf("scale=%.2lf, offset.x=%.2lf, offset.y=%.2lf\n", app.scale, app.offset.x, app.offset.y);

  // Set window hint
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,
	      "nearest");

  // Create renderer
  app.renderer = SDL_CreateRenderer(app.window,
				    -1,
				    rendererFlags);
  if (!app.renderer) {
    printf("Could not create renderer: %s\n", SDL_GetError());
  }

  // Initialize image
  if (!IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG)) {
    printf("Could not init SDL_image: %s\n", SDL_GetError());
  }

  // Initialize ttf
  if( TTF_Init() == -1 ) {
    printf("Could not init SDL_ttf: %s\n", SDL_GetError());
  }

  // Initialize mixer
  if(Mix_OpenAudio(22050, MIX_DEFAULT_FORMAT, 2, 4096) == -1) {
    printf("Could not init SDL_mixer: %s\n", SDL_GetError());
  }
}

void APP_Create(void) {
  memset(&app, 0, sizeof(App));

  // Set window
  app.windowTitle = APP_WINDOW_TITLE;
  app.windowX = app.windowY = SDL_WINDOWPOS_UNDEFINED;
  app.windowW = APP_SCREEN_WIDTH;
  app.windowH = APP_SCREEN_HEIGHT;
  app.windowFlags = 0;

  // Set background color (0, 0, 0, 255)
  app.backgroundColor.a = 255;

  // Set keymap
  app.input_A = SDL_SCANCODE_Z;
  app.input_B = SDL_SCANCODE_X;
  app.input_L = SDL_SCANCODE_A;
  app.input_R = SDL_SCANCODE_S;
  app.input_Start = SDL_SCANCODE_RETURN;
  app.input_Select = SDL_SCANCODE_LSHIFT;
  app.input_Up = SDL_SCANCODE_UP;
  app.input_Down = SDL_SCANCODE_DOWN;
  app.input_Left = SDL_SCANCODE_LEFT;
  app.input_Right = SDL_SCANCODE_RIGHT;

  // Create app
  init();
}

void APP_CreateByFile(const char *filename) {
  memset(&app, 0, sizeof(App));

  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;
  
  // Set window
  line = READER_getline(&reader);
  app.windowTitle = READER_strcpy(line);
  line = READER_getline(&reader);
  app.windowX = strcmp(line, "default") == 0 ? SDL_WINDOWPOS_UNDEFINED : (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.windowY = strcmp(line, "default") == 0 ? SDL_WINDOWPOS_UNDEFINED : (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.windowW = strcmp(line, "default") == 0 ? APP_SCREEN_WIDTH : (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.windowH = strcmp(line, "default") == 0 ? APP_SCREEN_HEIGHT : (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.windowFlags = strcmp(line, "SDL_WINDOW_FULLSCREEN_DESKTOP") == 0 ? SDL_WINDOW_FULLSCREEN_DESKTOP : (Uint32)READER_strtol(line, 16);
  
  // Set background color
  line = READER_getline(&reader);
  app.backgroundColor.r = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.backgroundColor.g = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.backgroundColor.b = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.backgroundColor.a = (int)READER_strtol(line, 10);

  // Set keymap
  line = READER_getline(&reader);
  app.input_A = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.input_B = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);  
  app.input_L = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);  
  app.input_R = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.input_Start = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.input_Select = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.input_Up = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);
  app.input_Down = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);  
  app.input_Left = (int)READER_strtol(line, 10);
  line = READER_getline(&reader);  
  app.input_Right = (int)READER_strtol(line, 10);

  READER_Destroy(&reader);

  // Create app
  init();

  #ifdef APP_DEBUG
    printf("windowTitle: %s\n"
         "windowX=%d, windowY=%d, windowW=%d, windowH=%d\n"
         "windowFlags=0x%08X\n"
         "input_A=%d, input_B=%d, input_L=%d, input_R=%d, input_Start=%d, input_Select=%d, input_Up=%d, input_Down=%d, input_Left=%d, input_Right=%d\n"
           "backgroundColor: r=%d, g=%d, b=%d, a=%d\n",
           app.windowTitle,
           app.windowX, app.windowY, app.windowW, app.windowH,
           app.windowFlags,
           app.input_A, app.input_B, app.input_L, app.input_R, app.input_Start, app.input_Select, app.input_Up, app.input_Down, app.input_Left, app.input_Right,
           app.backgroundColor.r, app.backgroundColor.g, app.backgroundColor.b, app.backgroundColor.a);
  #endif
}

void APP_updateTime(void) {
  app.time++;
}

void APP_prepareScene(void) {
  SDL_SetRenderDrawColor(app.renderer, app.backgroundColor.r, app.backgroundColor.g, app.backgroundColor.b, app.backgroundColor.a);
  SDL_RenderClear(app.renderer);
}

void APP_presentScene(void) {
  SDL_RenderPresent(app.renderer);
}

SDL_Texture * APP_loadTexture(const char *filename) {
  SDL_Texture *texture;
  texture = IMG_LoadTexture(app.renderer, filename);
  if (!texture) {
    SDL_SetError("Could not load texture from %s", filename);
  }
  return texture;
}

TTF_Font * APP_loadFont(const char *filename, int ptsize) {
  TTF_Font *font;
  font = TTF_OpenFont(filename, ptsize);
  if(!font) {
    printf("Could not load font: %s\n", TTF_GetError());
  }
  return font;
}



void APP_blit(SDL_Texture *texture, int x, int y, void (*modifier)(SDL_Rect *dstrect)) {
  SDL_Rect dstrect;

  SDL_QueryTexture(texture, NULL, NULL, &dstrect.w, &dstrect.h);
  
  dstrect.w *= app.scale;
  dstrect.h *= app.scale;
  
  dstrect.x = x * app.scale - (double)dstrect.w / 2 + app.offset.x;
  dstrect.y = y * app.scale - (double)dstrect.h / 2 + app.offset.y;

  if (modifier) {
    modifier(&dstrect);
  }
  SDL_RenderCopy(app.renderer, texture, NULL, &dstrect);
}

static void doKeyUp(SDL_KeyboardEvent *event);
static void doKeyDown(SDL_KeyboardEvent *event);

void APP_doInput(void) {
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    switch (event.type) {
    case SDL_QUIT:
      exit(0);
      break;
    case SDL_KEYDOWN:
      doKeyDown(&event.key);
      break;
    case SDL_KEYUP:
      doKeyUp(&event.key);
      break;
    default:
      break;
    }
  }
}

static void doKeyDown(SDL_KeyboardEvent *event) {
  if (event->repeat == 0) {
    app.keyboard[event->keysym.scancode] = 1;
  }
}

static void doKeyUp(SDL_KeyboardEvent *event) {
  if (event->repeat == 0) {
    app.keyboard[event->keysym.scancode] = 0;
  }
}

void APP_cleanup(void) {
  SDL_DestroyRenderer(app.renderer);
  SDL_DestroyWindow(app.window);
  Mix_CloseAudio();
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();
}

void APP_capFrameRate(long *then, float *remainder) {
  long wait, frameTime;
  wait = 16 + *remainder;
  *remainder -= (int)*remainder;
  frameTime = SDL_GetTicks() - *then;  
  wait -= frameTime;
  if (wait < 1) {
    wait = 1;
  }
  SDL_Delay(wait);
  *remainder += 0.667;
  *then = SDL_GetTicks();
}
