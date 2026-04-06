#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/getproc.h" 
int
main(int argc, char *argv[])
{
  struct proc_info ptable[64]; 
  struct proc_info *p;
  int count;
  int i;

  // Call system call 
  count = getprocs(ptable);
  
  if(count < 0){
    printf("ps: getprocs failed\n");
    exit(1);
  }

  printf("PID\tSTATE\tSIZE\tNAME\n");


  for(i = 0; i < count; i++){
    p = &ptable[i];
    printf("%d\t%s\t%d\t%s\n", p->pid, p->state, (int)p->size, p->name);
  }

  exit(0);
}