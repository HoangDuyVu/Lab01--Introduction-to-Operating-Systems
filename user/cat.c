#include "kernel/types.h"

#include "kernel/fcntl.h"

#include "user/user.h"

char buf[512];

void
cat(int fd, int fn)
{
  int i, n;
  char linebuf[1024];
  int line_len = 0;
  int line_no = 1;
  int at_line_start = 1;

  while((n = read(fd, buf, sizeof(buf))) > 0) {
    for (i = 0; i < n; i++) {
      if (at_line_start) {
        if (fn) {
          printf("%d ", line_no);
        }
        at_line_start = 0;
      }

      linebuf[line_len++] = buf[i];

      if (buf[i] == '\n') {
        if (write(1, linebuf, line_len) != line_len) {
          fprintf(2, "cat: write error 1\n");
          exit(1);
        }
        line_len = 0;
        at_line_start = 1;
        line_no++;
      } else if (line_len == (int)sizeof(linebuf)) {
        if (write(1, linebuf, line_len) != line_len) {
          fprintf(2, "cat: write error 2\n");
          exit(1);
        }
        line_len = 0;
      }
    }
  }

  if(n < 0){
    fprintf(2, "cat: read error\n");
    exit(1);
  }

  if (line_len > 0) {
    if (write(1, linebuf, line_len) != line_len) {
      fprintf(2, "cat: write error 3\n");
      exit(1);
    }
  }
}

int
main(int argc, char *argv[])
{
  int fd, i , flag = 0;

  // fprintf(2,"day la cat\n");
  // fprintf(2,"%d\n", argc);

  // for (i = 0; i < argc; i++)
  // printf("%s", argv[i]);
  // printf("\n");

  if(argc <= 1){
    fd = 0;
  }

  int ok = 1; 

  for (i = 1; i < argc; i++){
    if (argv[i][0] == '-') {
      if (argv[i][1] == 'n') {
        flag = 1;
      }
    }
  }

  for(i = 1; i < argc; i++){

    if (argv[i][0] == '-') {
      continue;
    }
    
    if((fd = open(argv[i], O_RDONLY)) < 0){
      fprintf(2, "cat: cannot open %s\n", argv[i]);
      exit(1);
    }

    ok = 0;
    cat(fd, flag);
    close(fd);
  }

  if (ok) {
    // fprintf(2, "cat: no files provided, reading from stdin\n");
    cat(0, flag);
  }
  exit(0);
}
