#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

#define HIJOS 3
#define ITERACIONES 200000000

volatile uint resultado;

void
trabajo_cpu(void)
{
  uint i;

  resultado = 0;

  for (i = 0; i < ITERACIONES; i++) {
    resultado = resultado + (i % 7);
  }
}

int
main(void)
{
  int i, pid;
  int pids[HIJOS];
  int creados = 0;
  int inicio, fin;
  int estado;
  int cantidad;
  int recibidos = 0;
  char señal = 'R';
  char dato;
  struct procinfo procesos[64];

  int ready[2];
  int release[2];

  if (pipe(ready) < 0 || pipe(release) < 0) {
    printf("Error al crear pipes\n");
    exit(1);
  }

  inicio = uptime();

  // Crear los procesos hijos.
  for (i = 0; i < HIJOS; i++) {
    pid = fork();

    if (pid < 0) {
      printf("Error al crear hijo\n");
      break;
    }

    if (pid == 0) {
      close(ready[0]);
      close(release[1]);

      trabajo_cpu();

      // Avisar al padre que terminó el trabajo.
      write(ready[1], &señal, 1);

      // Esperar autorización para terminar.
      read(release[0], &dato, 1);

      close(ready[1]);
      close(release[0]);

      exit(0);
    }

    pids[creados] = pid;
    creados++;
  }

  // El padre no necesita estos extremos.
  close(ready[1]);
  close(release[0]);

  // Esperar a que todos los hijos terminen su trabajo.
  while (recibidos < creados) {
    if (read(ready[0], &dato, 1) != 1)
      break;

    recibidos++;
  }

  close(ready[0]);

  // Consultar estadísticas mientras los hijos siguen vivos.
  cantidad = getprocs(procesos, 64);

  printf("\nPID\tDISPATCHES\tNAME\n");

  for (i = 0; i < cantidad; i++) {
    int j;

    for (j = 0; j < creados; j++) {
      if (procesos[i].pid == pids[j]) {
        printf("%d\t%d\t\t%s\n",
               procesos[i].pid,
               procesos[i].dispatches,
               procesos[i].name);
      }
    }
  }

  // Permitir que los hijos terminen.
  for (i = 0; i < creados; i++) {
    write(release[1], &señal, 1);
  }

  close(release[1]);

  // Recoger los procesos hijos.
  for (i = 0; i < creados; i++) {
    wait(&estado);
  }

  fin = uptime();

  printf("\nTiempo transcurrido: %d ticks\n", fin - inicio);

  exit(0);
}