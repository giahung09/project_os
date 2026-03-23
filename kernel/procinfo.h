#ifndef _PROCINFO_H_
#define _PROCINFO_H_

struct procinfo {
  int pid;         
  int ppid;        
  int state;       
  uint64 sz;       
  char name[16];   
};

#endif