#ifndef AUDIO_H
#define AUDIO_H

#include "common.h"
#include "reader.h"

typedef struct {
  Mix_Music **sounds;
  size_t soundCnt;
  int lastplay;                 /* Save the last play-signal*/
} AudioSound;

typedef struct {
  Mix_Chunk *music;
  bool loop;  
  int channel;
} AudioMusic;

void AUDIO_SOUND_CreateByFile(AudioSound *as, const char *filename);
void AUDIO_SOUND_Update(AudioSound *as, int *play, int soundIdx);
void AUDIO_SOUND_Destroy(AudioSound *as);

void AUDIO_MUSIC_CreateByFile(AudioMusic *am, const char *filename);
void AUDIO_MUSIC_play(AudioMusic *am);
void AUDIO_MUSIC_switch(AudioMusic *am);
void AUDIO_MUSIC_resume(AudioMusic *am);
void AUDIO_MUSIC_pause(AudioMusic *am);
void AUDIO_MUSIC_Destroy(AudioMusic *am);

#endif
