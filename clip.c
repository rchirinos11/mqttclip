#include "clip.h"
#include <stdio.h>
#include <stdlib.h>

char *get_clipboard() {
  FILE *fp = popen("wl-paste", "r");
  if (!fp)
    return NULL;

  size_t size = 0, cap = 4096;
  char *buff = malloc(cap);
  if (!buff) {
    pclose(fp);
    return NULL;
  }

  size_t n;
  while ((n = fread(buff + size, 1, cap - size, fp)) > 0) {
    size += n;
    if (size < cap) {
      continue;
    }

    cap *= 2;
    char *tmp = realloc(buff, cap);
    if (!tmp) {
      free(buff);
      pclose(fp);
      return NULL;
    }
    buff = tmp;
  }

  pclose(fp);
  buff[size] = 0;
  return buff;
}

int update_clipboard(char *text) {
  FILE *fp = popen("wl-copy", "w");
  if (fp) {
    fputs(text, fp);
    pclose(fp);
    return 0;
  }
  return 1;
}
