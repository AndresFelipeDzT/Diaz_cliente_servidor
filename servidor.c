/***********************************************************
* Pontificia Universidad Javeriana
* Sistemas Operativos
* Andres Felipe Diaz Torres
* Tema: Fork Pipe Named
* Descripcion: implementacon de Servidor para el cliente...
* Crea un archivo FIFO y cuando el cliente envia un mensaje
* lo iniverte y lo devuelve hasta recibir "end"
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
void reverse_string(char *);
int main() {
//Variables para el funcionamiento del codigo
   int fd;
   char readbuf[80];
   char end[10];
   int to_end;
   int read_bytes;
   
   // Crea el archivo FIFO en caso de que este no existiera
   mkfifo(FIFO_FILE, S_IFIFO|0640);
   strcpy(end, "end");
//Abre el archivo FIFO
   fd = open(FIFO_FILE, O_RDWR);
   while(1) { //Lee el contenido del archivo
      read_bytes = read(fd, readbuf, sizeof(readbuf));
      readbuf[read_bytes] = '\0';
      printf("FIFOSERVER: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      to_end = strcmp(readbuf, end);
      //Cierra la apertura de lectura liberando recursos y realizando una buena practica
      if (to_end == 0) {
         close(fd);
         break;
      }
//Llama a la funcion para revertir el mensaje
      reverse_string(readbuf);
      printf("FIFOSERVER: Sending Reversed String: \"%s\" and length is %d\n", readbuf, (int) strlen(readbuf));
//Envia el mensaje invertido
      write(fd, readbuf, strlen(readbuf));
      /*
      sleep - This is to make sure other process reads this, otherwise this
      process would retrieve the message
      */
      sleep(2);
   }
   return 0;
}
//Funcion para revertir el mensaje recibido
void reverse_string(char *str) {
//Variables para dicho proceso
   int last, limit, first;
   char temp;
//Indica que last es la ultima posicion de la cadena de caracteres
   last = strlen(str) - 1;
   limit = last/2;
//Inicia el primero en la posicion 0
   first = 0;
 //Recorre un bucle mientras el primero sea menor que el ultimo  
//este primero va en aumento y el ultimo va decreciendo 
   while (first < last) {
      temp = str[first];
      str[first] = str[last]; //Reordena los caracteres
      str[last] = temp;
      first++;
      last--;
   }
   return;
}