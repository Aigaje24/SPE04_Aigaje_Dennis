#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "comun.h"

int main(void) {
    /* Bloque 2: Abrir la memoria compartida existente (SIN O_CREAT) */
    int fd = shm_open(NOMBRE_SHM, O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open (asegurate de ejecutar primero ./emisor)");
        return 1;
    }

    /* Bloque 3: Mapear la misma estructura en este proceso */
    DatosCompartidos *datos = mmap(NULL, sizeof(DatosCompartidos),
                                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (datos == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    close(fd);

    /* Bloque 4: Esperar a que el emisor envie un mensaje */
    printf("RECEPTOR: Conectado. Esperando mensaje del emisor...\n");
    fflush(stdout);

    while (datos->estado != 1) {
        usleep(100000);
    }

    printf("RECEPTOR: Mensaje recibido: \"%s\"\n", datos->mensaje);

    /* Bloque 5: Procesar el mensaje y devolver la respuesta (version base) */
    int len = (int)strlen(datos->mensaje);
    for (int i = 0; i < len / 2; i++) {
        char temp = datos->mensaje[i];
        datos->mensaje[i] = datos->mensaje[len - 1 - i];
        datos->mensaje[len - 1 - i] = temp;
    }

    datos->estado = 2;
    printf("RECEPTOR: Respuesta enviada: \"%s\"\n", datos->mensaje);

    /* Bloque 6: Desmapear y terminar (sin shm_unlink) */
    munmap(datos, sizeof(DatosCompartidos));
    return 0;
}
