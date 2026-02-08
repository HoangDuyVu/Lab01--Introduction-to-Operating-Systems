#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/getproc.h" // Import struct chung

int
main(int argc, char *argv[])
{
  struct proc_info ptable[64]; // Tạo mảng chứa tối đa 64 process
  struct proc_info *p;
  int count;
  int i;

  // Gọi system call lấy dữ liệu
  count = getprocs(ptable);
  
  if(count < 0){
    printf("ps: getprocs failed\n");
    exit(1);
  }

  // In tiêu đề
  printf("PID\tSTATE\tSIZE\tNAME\n");

  // Duyệt và in danh sách
  for(i = 0; i < count; i++){
    p = &ptable[i];
    printf("%d\t%s\t%d\t%s\n", p->pid, p->state, (int)p->size, p->name);
  }

  exit(0);
}