#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;
  char *tipo;
  uint64 bloques;

  // Validar que se haya pasado exactamente un argumento
  if(argc != 2){
    fprintf(2, "Uso: fileinfo <ruta_del_archivo>\n");
    exit(1);
  }

  // Abrir el archivo en modo solo lectura
  fd = open(argv[1], O_RDONLY);
  if(fd < 0){
    fprintf(2, "fileinfo: no se puede abrir '%s' (archivo inexistente o sin acceso)\n", argv[1]);
    exit(1);
  }

  // Obtener los metadatos del inodo
  if(fstat(fd, &st) < 0){
    fprintf(2, "fileinfo: no se pudo obtener informacion de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  // Identificar el tipo de archivo
  switch(st.type){
    case T_DIR:
      tipo = "Directorio";
      break;
    case T_FILE:
      tipo = "Archivo regular";
      break;
    case T_DEVICE:
      tipo = "Dispositivo";
      break;
    default:
      tipo = "Desconocido";
      break;
  }

  // Calcular bloques estimados redondeando hacia arriba
  if(st.size == 0){
    bloques = 0;
  } else {
    bloques = (st.size + BSIZE - 1) / BSIZE;
  }

  // Mostrar resultados
  printf("Archivo          : %s\n", argv[1]);
  printf("Tipo             : %s\n", tipo);
  printf("Inodo            : %d\n", st.ino);
  printf("Tamano           : %d bytes\n", (int)st.size);
  printf("Enlaces          : %d\n", st.nlink);
  printf("Tamano de bloque : %d bytes\n", BSIZE);
  printf("Bloques de datos : %d (estimado)\n", (int)bloques);

  close(fd);
  exit(0);
}