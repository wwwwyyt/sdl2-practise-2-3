#include "reader.h"

static int ungetlineCnt = 0;

static void freelines(char **lines) {
  if (!lines) return;
  for (char **p = lines; *p; ++p) free(*p);
  free(lines);
}

void READER_Create(Reader *reader, const char *filename) {
  memset(reader, 0, sizeof(Reader));
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    printf("READER_Create: Cannot open file %s\n", filename);
  }
  reader->fp = fp;
}

void READER_Destroy(Reader *reader) {
  fclose(reader->fp);
  freelines(reader->lines);
}

char **READER_readlines(Reader *reader) {
  if (!reader->fp) {
    printf("READER_readlines: Not a valid fp\n");
    return NULL;
  }
  char *buf = NULL;
  size_t bufSize = 0;
  char **out = NULL;
  size_t cap = 0, n = 0;

  while (1) {
    ssize_t len = getline(&buf, &bufSize, reader->fp);
    if (len == -1) break;
    if (len > 0 && buf[len - 1] == '\n')
      buf[len - 1] = '\0';
    if (n + 2 > cap) {
      cap = cap ? cap * 2 : 16;
      char **tmp = realloc(out, cap * sizeof *tmp);
      if (!tmp) goto fail;
      out = tmp;
    }
    out[n++] = strdup(buf);
    if (!out[n - 1]) goto fail;
  }
  free(buf);

  out[n] = NULL;
  reader->lines = out;
  return out;

 fail:
  free(buf);
  freelines(out);
  return NULL;
}

char* READER_getline(Reader *r) {
  if (!r->fp) {
    puts("Not a valid fp");
    return NULL;
  }
  char *line = NULL;
  if (ungetlineCnt == 0) {
    if (fgets(r->buf[r->buftop], READER_MAX_LINE, r->fp) == NULL) {
      return NULL;
    }
    r->buf[r->buftop][strlen(r->buf[r->buftop]) - 1] = '\0';
    if (ferror(r->fp)) {
      puts("Error accurred while read a line");
    }
    line = r->buf[r->buftop];
    r->buftop = (r->buftop + 1) % READER_BUF_SIZE;
  } else {
    if (r->buftop == 0) {
      line = r->buf[READER_BUF_SIZE - 1];
    } else {
      line = r->buf[r->buftop - 1];
    }
    ungetlineCnt--;
  }
  return line;
}

void READER_ungetline(Reader *r) {
  ungetlineCnt++;
}

long READER_strtol(char *str, int base) {
  char *end;
  errno = 0;
  long res = strtol(str, &end, base);
  if (end == str) {
    printf("No digits were found.\n");
  } else if (errno == ERANGE) {
    printf("Number out of range.\n");
  }
  return res;
}

double READER_strtod(char *str) {
  char *end;
  errno = 0;
  double res = strtod(str, &end);
  if (end == str) {
    printf("No digits were found.\n");
  } else if (errno == ERANGE) {
    printf("Number out of range.\n");
  }
  return res;  
}

char *READER_strcmp(char *str) {
  char *newstr = (char *)malloc((strlen(str) + 1) * sizeof(char));
  strcpy(newstr, str);
  return newstr;
}

void READER_test(void) {
  Reader r;
  char *line;
  READER_Create(&r, "tests/reader.txt");
  puts("READER_test");
  
  line = READER_getline(&r);
  puts(line);
  line = READER_getline(&r);
  puts(line);
  line = READER_getline(&r);
  puts(line);

  READER_ungetline(&r);
  READER_ungetline(&r);
  READER_ungetline(&r);  

  line = READER_getline(&r);
  puts(line);
  line = READER_getline(&r);
  puts(line);
  line = READER_getline(&r);
  puts(line);
  
  READER_Destroy(&r);
}
