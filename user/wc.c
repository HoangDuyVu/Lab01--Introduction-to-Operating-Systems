#include "kernel/types.h"

#include "kernel/stat.h"

#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

void wc(int fd, char *name, int fl, int fw, int fc) {
  int i, n;
  int l, w, c, inword;

  l = w = c = 0;
  inword = 0;
  while ((n = read(fd, buf, sizeof(buf))) > 0) {
    for (i = 0; i < n; i++) {
      c++;
      if (buf[i] == '\n')
        l++;
      if (strchr(" \r\t\n\v", buf[i]))
        inword = 0;
      else if (!inword) {
        w++;
        inword = 1;
      }
    }
  }
  if (n < 0) {
    printf("wc: read error\n");
    exit(1);
  }

  if (fl)
    printf("%d ", l);
  if (fw)
    printf("%d ", w);
  if (fc)
    printf("%d ", c);
  printf("%s\n", name);
}

int main(int argc, char *argv[]) {
  int fd, i;

  // printf("%d\n", argc);

  // for (i = 0; i < argc; i++)
  // printf("%s", argv[i]);
  // printf("\n");

  if (argc <= 1) {
    fd = 0;
  }

  int ok = 1;

  int fl = 0, fw = 0, fc = 0;

  for (i = 1; i < argc; i++)
    if (argv[i][0] == '-') {

      // printf("option: %s\n", argv[i]);

      if (argv[i][1] == 'l')
        fl = 1;
      else if (argv[i][1] == 'w')
        fw = 1;
      else if (argv[i][1] == 'c')
        fc = 1;
    }

  if (!fl && !fw && !fc) {
    fl = 1;
    fw = 1;
    fc = 1;
  }

  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      continue;
    }

    if ((fd = open(argv[i], O_RDONLY)) < 0) {
      printf("wc: cannot open %s\n", argv[i]);
      exit(1);
    }

    ok = 0;

    wc(fd, argv[i], fl, fw, fc);
    close(fd);
  }

  if (ok) {
    // printf("wc: no files provided, reading from stdin\n");
    wc(0, "", fl, fw, fc);
  }

  exit(0);
}
