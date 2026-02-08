#ifndef _GETPROC_H_
#define _GETPROC_H_

struct proc_info {
  int pid;             // Process ID
  char name[16];       // Tên process
  char state[16];      // Trạng thái (run, sleep...)
  uint64 size;         // Kích thước bộ nhớ
};

#endif