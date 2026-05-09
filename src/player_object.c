#include "player_object.h"

void PLAYER_OBJECT_CreateByFile(PlayerObject *pE, char *filename) {
  memset(pE, 0, sizeof(PlayerObject));
  LIST_Create(&(pE->shooters));
  PLAYER_Create(&(pE->player));
  OBJECT_Create(&(pE->object));
  
  Reader reader;
  READER_Create(&reader, filename);
  char *line = NULL;

  // Set player
  line = READER_getline(&reader);
  float speed = (float)READER_strtod(line);
  PLAYER_setSpeed(&(pE->player), speed);

  // Create sprite
  line = READER_getline(&reader);
  size_t spriteNum = (size_t)READER_strtol(line, 10);
  // SPRITE_Create(&(pE->sprites), spriteNum);
  for (size_t cnt = 0; cnt < spriteNum; ++cnt) {
    line = READER_getline(&reader);
    // SPRITE_load_frame(&(pE->sprites), cnt, line);
  }

  // Create object
  line = READER_getline(&reader);  
  double X = READER_strtod(line);
  line = READER_getline(&reader);  
  double Y = READER_strtod(line);
  line = READER_getline(&reader);  
  size_t radius = (size_t)READER_strtol(line, 10);
  OBJECT_setP(&(pE->object), X, Y);
  OBJECT_set_radius(&(pE->object), radius);

  // Create shooter
  line = READER_getline(&reader);  
  size_t shooterNum = (size_t)READER_strtol(line, 10);

  for (size_t cnt = 0; cnt < shooterNum; ++cnt) {
    Shooter *shooter = (Shooter *)malloc(sizeof(Shooter));

    line = READER_getline(&reader);
    int maxBulletNum = (int)READER_strtol(line, 10);
    line = READER_getline(&reader);
    double offsetX = READER_strtod(line);
    line = READER_getline(&reader);
    double offsetY = READER_strtod(line);
    line = READER_getline(&reader);
    double direction = READER_strtod(line);
    line = READER_getline(&reader);
    double speed = READER_strtod(line);
    line = READER_getline(&reader);
    int shootInterval = (int)READER_strtol(line, 10);
    line = READER_getline(&reader);
    char *bulletTexturePath = line;
    line = READER_getline(&reader);
    int damage = (int)READER_strtol(line, 10);
    line = READER_getline(&reader);
    size_t radius = (size_t)READER_strtol(line, 10);
  
    SHOOTER_Create(shooter, maxBulletNum);
    SHOOTER_setOffset(shooter, offsetX, offsetY);
    SHOOTER_setFlyingV_deg(shooter, direction, speed);
    SHOOTER_setShootInterval(shooter, shootInterval);
    SHOOTER_setBulletTexturePath(shooter, bulletTexturePath);
    SHOOTER_setBulletDamage(shooter, damage);
    SHOOTER_setBulletRadius(shooter, radius);

    PLAYER_OBJECT_add_shooter(pE, shooter);
  }
  // End create shooter
 
  READER_Destroy(&reader);
}

void PLAYER_OBJECT_Update(PlayerObject *pE, int *shootSignal, int *upSignal, int *downSignal, int *leftSignal, int *rightSignal) {
  
  for (ListNode *p = pE->shooters.head; p != NULL; p = p->next) {
    SHOOTER_Update((Shooter *)p->data, &(pE->object), shootSignal);
  }

  PLAYER_Update(&(pE->player), &(pE->object), upSignal, downSignal, leftSignal, rightSignal);

  // SPRITE_Update(&(pE->sprites), 0, &(pE->object));
}

void PLAYER_OBJECT_add_shooter(PlayerObject *pE, Shooter *shooter) {
  LIST_push_back(&(pE->shooters), shooter);
}
