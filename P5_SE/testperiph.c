#include <stdio.h>
#include <stdlib.h>
#include "xparameters.h"
#include "mb_interface.h" // NECESARIO para putfsl
#include "xil_printf.h"
#include "xil_cache.h"


#define SHIFT_COL   16
#define SHIFT_ROW   12
#define SHIFT_COLOR 0


#define RECT_WIDTH  50
#define RECT_HEIGHT 40




int leer_entero() {
    char buffer[10];
    int pos = 0;
    char c;

    // Limpiamos buffer
    for(int i=0; i<10; i++) buffer[i] = 0;

    while(1) {
        c = inbyte(); // Espera a recibir un carácter del teclado

        // Si pulsamos Enter (\r o \n)
        if (c == '\r' || c == '\n') {
            outbyte('\r'); outbyte('\n'); // Salto de línea visual
            break;
        }

        // Si es un número (0-9)
        if (c >= '0' && c <= '9') {
            outbyte(c); // Eco: Muestra lo que escribes en la terminal
            if (pos < 9) {
                buffer[pos++] = c;
            }
        }
    }
    return atoi(buffer);
}


void dibujar_rectangulo_fsl(int x_inicio, int y_inicio, int color) {
    int i, j;
    unsigned int dato_fsl;


    for (i = 0; i < RECT_HEIGHT; i++) {
        for (j = 0; j < RECT_WIDTH; j++) {

            int fila_actual = y_inicio + i;
            int col_actual  = x_inicio + j;


            dato_fsl = (col_actual << SHIFT_COL) |
                       (fila_actual << SHIFT_ROW) |
                       (color << SHIFT_COLOR);

            putfsl(dato_fsl, 0);
        }
    }
}

// --- MAIN ---
int main() {
    int fila_user, col_user, color_user;

    Xil_ICacheEnable();
    Xil_DCacheEnable();

    print("\n\r--- CONTROL VGA POR FSL ---\n\r");
    print("Asegurate de que el puerto FSL esta conectado en Vivado.\n\r");

    while(1) {
        print("\n\r--- Nuevo Rectangulo ---\n\r");

        // 1. Pedir Fila
        print("Introduce Fila (Y): ");
        fila_user = leer_entero();

        // 2. Pedir Columna
        print("Introduce Columna (X): ");
        col_user = leer_entero();

        // 3. Pedir Color
        // Ej: Rojo=0xF00, Verde=0x0F0 (depende de tu IP)
        print("Introduce Color (entero o hex simple): ");
        color_user = leer_entero();

        xil_printf("Dibujando en (%d, %d) color %d...\n\r", col_user, fila_user, color_user);

        // 4. Enviar datos al hardware
        dibujar_rectangulo_fsl(col_user, fila_user, color_user);

        print("Hecho.\n\r");
    }

    Xil_DCacheDisable();
    Xil_ICacheDisable();
    return 0;
}
