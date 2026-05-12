#include "audio.h"

void AUDIO_SOUND_CreateByFile(AudioSound *as, const char *filename) {
  memset(as, 0, sizeof(AudioSound));
  
  Reader reader;
  READER_Create(&reader, filename);
  char *line;

  line = READER_getline(&reader);
  as->soundCnt = (size_t)READER_strtol(line, 10);
  as->sounds = (Mix_Music **)malloc(as->soundCnt * sizeof(Mix_Music *));

  for (int i = 0; i < as->soundCnt; ++i) {
    line = READER_getline(&reader);
    as->sounds[i] = Mix_LoadMUS(line);
  }

  READER_Destroy(&reader);
}

void AUDIO_SOUND_Update(AudioSound *as, int *play, int soundIdx) {
  if (*play == 1 && as->lastplay == 0) {  // negative edge
    Mix_PlayMusic(as->sounds[soundIdx], 1);
  }

  // save last play-signal
  as->lastplay = *play;
}

void AUDIO_SOUND_Destroy(AudioSound *as) {
  for (int i = 0; i < as->soundCnt; ++i) {
    Mix_FreeMusic(as->sounds[i]);
  }
  free(as->sounds);
  memset(as, 0, sizeof(AudioSound));
}

void AUDIO_MUSIC_CreateByFile(AudioMusic *am, const char *filename) {
  memset(am, 0, sizeof(AudioMusic));

  Reader reader;
  READER_Create(&reader, filename);
  char *line;

  line = READER_getline(&reader);
  am->music = Mix_LoadWAV(line);

  line = READER_getline(&reader);
  am->loop = (bool)READER_strtol(line, 10);

  READER_Destroy(&reader);
}

void AUDIO_MUSIC_play(AudioMusic *am) {
  Mix_PlayChannel(am->channel, am->music, (int)am->loop);
}

void AUDIO_MUSIC_switch(AudioMusic *am) {
  if(Mix_Paused(am->channel)) {
    Mix_Resume(am->channel);
  } else {
    Mix_Pause(am->channel);
  }
}

void AUDIO_MUSIC_resume(AudioMusic *am) {
    Mix_Resume(am->channel);
}

void AUDIO_MUSIC_pause(AudioMusic *am) {
    Mix_Pause(am->channel);
}

void AUDIO_MUSIC_Destroy(AudioMusic *am) {
  Mix_FreeChunk(am->music);
}
