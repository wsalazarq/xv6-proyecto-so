#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int
main(void)
{
  struct procinfo procesos[64];
  int cantidad;

  cantidad = getprocs(procesos, 64);

  if (cantidad < 0) {
    printf("Error al obtener procesos\n");
    exit(1);
  }

  printf("PID\tSTATE\t\tDISPATCHES\tNAME\n");

  for (int i = 0; i < cantidad; i++) {
    printf("%d\t%s\t\t%d\t\t%s\n",
           procesos[i].pid,
           procesos[i].state,
           procesos[i].dispatches,
           procesos[i].name);
  }

  exit(0);
}