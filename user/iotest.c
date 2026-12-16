#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define TOTAL_BYTES (16 * 1024) // 16 KiB = 16384 bytes
#define MAX_BUF 1024

void
ejecutar_prueba(int buf_size)
{
  char buf[MAX_BUF];
  int fd;
  int escritos = 0, leidos = 0;
  int calls_write = 0, calls_read = 0;
  int t_inicio, t_fin, ticks_write, ticks_read;
  char *nombre_archivo = "iotmp.dat";

  // Llenar el bufer con datos de prueba
  for(int i = 0; i < buf_size; i++){
    buf[i] = 'A' + (i % 26);
  }

  // 1. Fase de escritura
  unlink(nombre_archivo);
  fd = open(nombre_archivo, O_CREATE | O_WRONLY);
  if(fd < 0){
    fprintf(2, "iotest: error al crear archivo temporal\n");
    exit(1);
  }

  t_inicio = uptime();
  while(escritos < TOTAL_BYTES){
    int n = write(fd, buf, buf_size);
    if(n != buf_size){
      fprintf(2, "iotest: error en write()\n");
      close(fd);
      exit(1);
    }
    escritos += n;
    calls_write++;
  }
  t_fin = uptime();
  ticks_write = t_fin - t_inicio;
  close(fd);

  // 2. Fase de lectura
  fd = open(nombre_archivo, O_RDONLY);
  if(fd < 0){
    fprintf(2, "iotest: error al abrir archivo temporal para lectura\n");
    exit(1);
  }

  t_inicio = uptime();
  while(leidos < TOTAL_BYTES){
    int n = read(fd, buf, buf_size);
    if(n <= 0){
      fprintf(2, "iotest: error en read()\n");
      close(fd);
      exit(1);
    }
    leidos += n;
    calls_read++;
  }
  t_fin = uptime();
  ticks_read = t_fin - t_inicio;
  close(fd);

  // Limpiar archivo temporal
  unlink(nombre_archivo);

  // Imprimir fila de resultados
  printf("%d bytes\t| write: %d calls, %d ticks\t| read: %d calls, %d ticks\n",
         buf_size, calls_write, ticks_write, calls_read, ticks_read);
}

int
main(int argc, char *argv[])
{
  int tamanos[] = {1, 128, 1024};

  printf("=== Prueba de E/S (16 KiB = %d bytes) ===\n", TOTAL_BYTES);
  for(int i = 0; i < 3; i++){
    ejecutar_prueba(tamanos[i]);
  }

  exit(0);
}