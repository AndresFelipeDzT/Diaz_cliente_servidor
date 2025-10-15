/***********************************************************
* Pontificia Universidad Javeriana
* Sistemas Operativos
* Andres Felipe Diaz Torres
* Tema: Fork Pipe Named
* Descripcion: implementacon de Cliente para el servidor...
* puede enviar mensajes al servidor y recibir las respuestas invertidas
* Fecha: 14/10/2025
************************************************************/
//Librerias necesarias para el funcionamiento del codigo
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#define FIFO_FILE "/tmp/fifo_twoway"
int main() {
//Variables para el funcionamiento del codigo
   int fd;
   int end_process;
   int stringlen;
   int read_bytes;
   char readbuf[80];
   char end_str[5];
//Explica el funcionamiento de envio de mensajes y como terminar el proceso
   printf("FIFO_CLIENT: Send messages, infinitely, to end enter \"end\"\n");
//Crea el archivo FIFO para escritura y escritura si ya existia lo abre
   fd = open(FIFO_FILE, O_CREAT|O_RDWR);
   strcpy(end_str, "end");
   
   while (1) {
//Pide una cadena
      printf("Enter string: ");
//Usando fgets obtiene los contenidos que ponga el usuario
      fgets(readbuf, sizeof(readbuf), stdin);
      stringlen = strlen(readbuf);
      readbuf[stringlen - 1] = '\0';
      end_process = strcmp(readbuf, end_str);
      
      //printf("end_process is %d\n", end_process);
      if (end_process != 0) {
//Dado a que no indica el fin del proceso la envia al servidor, la escribe
         write(fd, readbuf, strlen(readbuf));
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
//Lee la respuesta que le enviaron desde el servidor
         read_bytes = read(fd, readbuf, sizeof(readbuf));
         readbuf[read_bytes] = '\0';
         printf("FIFOCLIENT: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      } else {//El mensaje es END y debe terminar
//Escribe end y se lo envia al servidor para que tambien termine el proceso
         write(fd, readbuf, strlen(readbuf));
//Informa que lo envio y cierra el archivo FIFO para liberar recursos ya que se termino el proceso
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
         close(fd);
         break;
      }
   }
   return 0;
}