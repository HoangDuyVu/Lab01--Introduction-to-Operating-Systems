#ifndef _GETPROC_H_
#define _GETPROC_H_

struct proc_info {
  int pid;             // Process ID
  char name[16];       // Process name
  char state[16];      // Process state (run, sleep...)
  uint64 size;         // Memory size
};

#endif