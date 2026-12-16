
#ifndef MEMINFO_H
#define MEMINFO_H

#include "types.h"

struct meminfo {
  uint64 page_size;  //tamaño de cada página en bytes.
  uint64 free_pages;  //cantidad de páginas físicas libres.
  uint64 free_memory;  //memoria física libre en bytes.
  uint64 process_virtual_memory;  //tamaño del espacio virtual del proceso que ejecuta el comando.
};

#endif