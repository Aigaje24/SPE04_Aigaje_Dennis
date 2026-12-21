# Comunicación entre Procesos (IPC) con Memoria Compartida POSIX

Práctica de la asignatura **Sistemas Operativos (ITID452)** que implementa la comunicación entre dos procesos independientes en C (`emisor` y `receptor`) mediante memoria compartida POSIX (`/dev/shm`), utilizando una bandera de estado para coordinar turnos.

## Reto de modificación seleccionado (Sección 7)
Para esta entrega se eligió la **Opción A**: invertir el texto recibido de atrás hacia adelante directamente en memoria compartida (ejemplo: `"hola linux"` -> `"xunil aloh"`).

## Archivos del proyecto
* `comun.h`: Define el nombre del segmento de memoria compartida (`/ipc_practica_clase`), el tamaño máximo del mensaje (`256` bytes) y la estructura `DatosCompartidos`.
* `emisor.c`: Crea el segmento en `/dev/shm`, lee un mensaje desde teclado, espera la respuesta del receptor y elimina el segmento al finalizar.
* `receptor.c`: Se conecta a la memoria compartida existente, invierte el texto recibido (**Opción A**) y devuelve la respuesta al emisor.

## Compilación y ejecución

### 1. Compilar
```bash
gcc -Wall -Wextra emisor.c -o emisor -lrt
gcc -Wall -Wextra receptor.c -o receptor -lrt
```

### 2. Ejecutar (en dos terminales distintas)
* **Terminal 1:** `./emisor`
* **Terminal 2:** `./receptor`

