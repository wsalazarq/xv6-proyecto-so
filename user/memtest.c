//
#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

#define TEST_PAGES 4

int
main(void)
{
  struct meminfo inicial;
  struct meminfo despues;
  struct meminfo final;

  int bytes;
  char *memoria;

  if (meminfo(&inicial) < 0) {
    printf("Error al consultar memoria inicial\n");
    exit(1);
  }

  printf("=== MEMORIA INICIAL ===\n");
  printf("Paginas libres: %d\n", (int)inicial.free_pages);
  printf("Memoria libre: %d bytes\n", (int)inicial.free_memory);

  bytes = TEST_PAGES * (int)inicial.page_size;

  memoria = sbrk(bytes);

  if (memoria == (char *)-1) {
    printf("Error al reservar memoria\n");
    exit(1);
  }

  // Escribir en una posicion de cada pagina reservada.
  for (int i = 0; i < TEST_PAGES; i++) {
    memoria[i * (int)inicial.page_size] = 'A' + i;
  }

  if (meminfo(&despues) < 0) {
    printf("Error al consultar memoria despues de reservar\n");
    exit(1);
  }

  printf("\n=== DESPUES DE RESERVAR ===\n");
  printf("Paginas libres: %d\n", (int)despues.free_pages);
  printf("Memoria libre: %d bytes\n", (int)despues.free_memory);

  // Liberar la memoria reservada.
  if (sbrk(-bytes) == (char *)-1) {
    printf("Error al liberar memoria\n");
    exit(1);
  }

  if (meminfo(&final) < 0) {
    printf("Error al consultar memoria final\n");
    exit(1);
  }

  printf("\n=== DESPUES DE LIBERAR ===\n");
  printf("Paginas libres: %d\n", (int)final.free_pages);
  printf("Memoria libre: %d bytes\n", (int)final.free_memory);

  exit(0);
}
