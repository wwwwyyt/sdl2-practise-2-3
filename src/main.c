#include "main.h"

// This header files are for test
// Normally, they should be put into main.h
#include "text.h"
#include "stage.h"
#include "sprite.h"

App app;
TextManager tm;

int main(int argc, char *argv[]) {

  long then = 0; float remainder = 0; /* For keeping frame rate */

  // create
  APP_CreateByFile("scripts/app.txt");
  TEXT_CreateByFile("scripts/text.txt");
  
  atexit(APP_cleanup);

  // create (test)
  // Stage stage;
  // STAGE_CreateByFile(&stage, "scripts/stage.txt");
  Sprite sprite;
  SPRITE_CreateByFile(&sprite, "tests/sprite.txt");
  Object object = {160, 120, 0, 0, 0};
  
  while (1) {
    APP_prepareScene();
    APP_doInput();
    APP_updateTime();
    
    // update
    // STAGE_Update(&app, &stage);
    SPRITE_Update(&sprite, &object, app.time);
    
    APP_presentScene();
    APP_capFrameRate(&then, &remainder);
  }
  
  // destroy
  // STAGE_Destroy(&stage);
  
  TEXT_Destroy();
  
  return 0;
}
