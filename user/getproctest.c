#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int
main(void)
{
  struct procinfo procesos[64];
  int resultado;

  printf("=== Pruebas de getprocs ===\n");

  // Prueba 1: capacidad cero.
  resultado = getprocs(procesos, 0);
  printf("Max = 0: %d (esperado: 0)\n", resultado);

  // Prueba 2: capacidad negativa.
  resultado = getprocs(procesos, -1);
  printf("Max = -1: %d (esperado: -1)\n", resultado);

  // Prueba 3: capacidad superior a NPROC.
  resultado = getprocs(procesos, 65);
  printf("Max = 65: %d (esperado: -1)\n", resultado);

  // Prueba 4: dirección de memoria invalida.
  resultado = getprocs((struct procinfo *)(uint64)0xFFFFFFFF, 1);
  printf("Direccion invalida: %d (esperado: -1)\n", resultado);

  // Prueba 5: llamada válida.
  resultado = getprocs(procesos, 64);
  printf("Llamada valida: %d (esperado: mayor que 0)\n", resultado);

  exit(0);
}
