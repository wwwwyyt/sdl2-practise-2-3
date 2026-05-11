#ifndef READER_H
#define READER_H

#include "common.h"

#define READER_MAX_LINE 1024
#define READER_BUF_SIZE 4

typedef struct {
  FILE *fp;
  char *filename;
  char **lines;
  char buf[READER_BUF_SIZE][READER_MAX_LINE];
  int buftop;
  int ungetlineCnt;
} Reader;

void READER_Create(Reader *reader, const char *filename);
void READER_Destroy(Reader *reader);
char* READER_getline(Reader *r);
void READER_ungetline(Reader *r);
long READER_strtol(char *str, int base);
double READER_strtod(char *str);
char *READER_strcpy(char *str);

void READER_test(void);

char **READER_readlines(Reader *reader);  // Deprecated
#endif
