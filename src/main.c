#include "main.h"

// This header files are for test
// Normally, they should be put into main.h
#include "text.h"
#include "stage.h"

App app;
FontManager fm;

int main(int argc, char *argv[]) {
  // set locale
  setlocale(LC_ALL, "");

  long then = 0; float remainder = 0; /* For keeping frame rate */
  
  // create
  APP_CreateByFile("scripts/app.txt");
  FONT_M_CreateByFile("scripts/font_m.txt");
  
  atexit(APP_cleanup);

  // create (test)
  Stage stage;
  STAGE_CreateByFile(&stage, "scripts/stage.txt");
  
  while (1) {
    APP_prepareScene();
    APP_doInput();
    APP_updateTime();
    
    // update
    STAGE_Update(&app, &stage);
    
    APP_presentScene();
    APP_capFrameRate(&then, &remainder);
  }
  
  // destroy
  STAGE_Destroy(&stage);
  
  FONT_M_Destroy();
  
  return 0;
}
