#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

int
main(void)
{
  struct meminfo info;

  if (meminfo(&info) < 0) {
    printf("Error al obtener informacion de memoria\n");
    exit(1);
  }

  printf("INFORMACION DE MEMORIA\n");
  printf("Tamano de pagina: %d bytes\n", (int)info.page_size);
  printf("Paginas fisicas libres: %d\n", (int)info.free_pages);
  printf("Memoria fisica libre: %d bytes\n", (int)info.free_memory);
  printf("Memoria virtual del proceso: %d bytes\n",
         (int)info.process_virtual_memory);

  exit(0);
}
