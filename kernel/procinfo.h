#ifndef PROCINFO_H
#define PROCINFO_H

struct procinfo {
  int pid;
  int dispatches;
  char state[12];
  char name[16];
};

#endif