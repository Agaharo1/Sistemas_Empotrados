#include <stdio.h>
#include "xil_types.h"
#include "xparameters.h"
#include "xil_io.h"
#include "xil_cache.h"
#include "altavoz.h"
#include "teclado.h"
#include "rgb.h"
#include "matrizpuntos.h"

#define SILENCIO    0x00000000
#define DO          0x00000BAA
#define RE          0x00000A64
#define MI          0x00000942
#define FA          0x000008BD
#define SOL         0x000007C9
#define LA          0x000006F0
#define SI          0x0000062E
#define OCTAVA      3

#ifndef TECLADO_S00_AXI_SLV_REG0_OFFSET
#define TECLADO_S00_AXI_SLV_REG0_OFFSET 0
#endif

#define LONGITUD_SECUENCIA 7
#define NUM_SIMBOLOS 16

int maxNumNivel=7;
int minNumNivel=1;


const u32 FUENTE[16][7] = {
    {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110}, 
    {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}, 
    {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111}, 
    {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110}, 
    {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010}, 
    {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110}, 
    {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110}, 
    {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000}, 
    {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110}, 
    {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100}, 
    {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001}, 
    {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110}, 
    {0b01111, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b01111}, 
    {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110}, 
    {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111}, 
    {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000}  
};


void delay_audio(int delay){
    int i, j;
    for (i=0; i<delay; i=i+1)
        for (j=0; j<500; j=j+1){}
}


void delay_game(int cycles) {
    int i;
    for(i = 0; i < cycles; i++);
}

void ALTAVOZ_suena(uint32_t nota, uint32_t octava){
    ALTAVOZ_mWriteReg (XPAR_ALTAVOZ_0_S00_AXI_BASEADDR, 0, nota << octava);
}

void ALTAVOZ_calla(){
    ALTAVOZ_mWriteReg (XPAR_ALTAVOZ_0_S00_AXI_BASEADDR, 0, SILENCIO);
}

void set_rgb_color(u8 r, u8 g, u8 b) {
    RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR, RGB_S00_AXI_SLV_REG0_OFFSET, r);
    RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR, RGB_S00_AXI_SLV_REG1_OFFSET, g);
    RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR, RGB_S00_AXI_SLV_REG2_OFFSET, b);
}

void limpiar_matriz(void) {
    int fila, columna;
    u32 Data;
    for(fila = 0; fila < 7; fila++) {
        for(columna = 0; columna < 8; columna++) {
            Data = ((fila & 0x07) << 24) | ((columna & 0x07) << 17) | (0x00 << 8);
            MATRIZPUNTOS_mWriteReg(XPAR_MATRIZPUNTOS_0_S00_AXI_BASEADDR, 0, Data);
        }
    }
}

void mostrar_caracter(int index, int i) {
    if (index < 0 || index >= NUM_SIMBOLOS) return;
    int fila, columna;
    columna=i;
    u32 Data;
    for(fila = 0; fila < 7; fila++) {
        Data = ((fila & 0x07) << 24) |
               ((columna & 0x07) << 17) |
               ((FUENTE[index][fila] & 0x1F) << 8);
        MATRIZPUNTOS_mWriteReg(XPAR_MATRIZPUNTOS_0_S00_AXI_BASEADDR, 0, Data);
    }
}


void efecto_pulsacion() {
    ALTAVOZ_suena(SI, 4);
    delay_audio(200);
    ALTAVOZ_calla();

}

efecto_victoria() {

    int t_rapido = 1000;
    int t_medio  = 1600;
    int t_final  = 4800;


    ALTAVOZ_suena(DO, OCTAVA);   delay_audio(t_rapido);
    ALTAVOZ_suena(MI, OCTAVA);   delay_audio(t_rapido);
    ALTAVOZ_suena(SOL, OCTAVA);  delay_audio(t_rapido);


    ALTAVOZ_calla(); delay_audio(200);


    ALTAVOZ_suena(DO, OCTAVA);   delay_audio(t_rapido);
    ALTAVOZ_suena(MI, OCTAVA);   delay_audio(t_rapido);
    ALTAVOZ_suena(SOL, OCTAVA);  delay_audio(t_rapido);


    ALTAVOZ_calla(); delay_audio(200);


    ALTAVOZ_suena(LA, OCTAVA);    delay_audio(t_medio);
    ALTAVOZ_suena(SI, OCTAVA);    delay_audio(t_medio);
    ALTAVOZ_suena(DO, OCTAVA+1);  delay_audio(t_final);


    ALTAVOZ_calla();
}


void efecto_derrota() {
    ALTAVOZ_suena(FA, OCTAVA-1); 
    delay_audio(4000);           
    ALTAVOZ_suena(DO, OCTAVA-1); 
    delay_audio(6000);
    ALTAVOZ_calla();
}

u32 esperar_tecla(void) {
    u32 actual,validacion;

    while(1) {
        validacion = TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR, TECLADO_S00_AXI_SLV_REG1_OFFSET);

        if (validacion==1) {
        	actual=TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR, TECLADO_S00_AXI_SLV_REG0_OFFSET);

            efecto_pulsacion();

            TECLADO_mWriteReg(XPAR_TECLADO_0_S00_AXI_BASEADDR,TECLADO_S00_AXI_SLV_REG1_OFFSET,0);
            return actual;
        }
    }
}
static unsigned long next_random = 1; 


void mi_srand(unsigned int seed) {
    next_random = seed;
}


int mi_rand(void) {
    next_random = next_random * 1103515245 + 12345;
    return (unsigned int)(next_random / 65536) % 32768;
}
void start(){
	int seed_counter=0;
	int valor=0;
    int t = 066666;
	while(valor>3 || valor<1){

		xil_printf("Pulsa 1 2 o 3 para seleccionar el nivel\r\n");
		
		set_rgb_color(50, 50, 50);
		int contar=0;


		while (1) {
			u32 validacion = TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR, TECLADO_S00_AXI_SLV_REG1_OFFSET);

			if (validacion==1) {

				valor=TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR, TECLADO_S00_AXI_SLV_REG0_OFFSET);
				efecto_pulsacion();
	            TECLADO_mWriteReg(XPAR_TECLADO_0_S00_AXI_BASEADDR,TECLADO_S00_AXI_SLV_REG1_OFFSET,0);
				break;
			}
			if(seed_counter%t==0 && contar==0){
				set_rgb_color(200, 200, 50);
				contar=1;
			}else if(seed_counter%t==0){
				set_rgb_color(50, 50, 50);
				contar=0;
			}
			seed_counter++; 
		}

	}
	switch(valor){
	case 1: maxNumNivel=3;
			minNumNivel=1;
		break;
	case 2: maxNumNivel=5;
			minNumNivel=4;
		break;
	case 3:maxNumNivel=8;
			minNumNivel=6;
	}

	
	mi_srand(seed_counter);
	xil_printf("Has seleccionado el nivel: %d\r\n", valor);

}

int main() {
    Xil_ICacheEnable();
    Xil_DCacheEnable();

    int secuencia[LONGITUD_SECUENCIA];
    int i;
    int juego_activo = 1;
    int longitud=0;

    xil_printf("--- Inicio Juego Memory con Sonido ---\r\n");

    
    MATRIZPUNTOS_mWriteReg(XPAR_MATRIZPUNTOS_0_S00_AXI_BASEADDR, 4, 875);
    set_rgb_color(0, 0, 0);
    limpiar_matriz();
    ALTAVOZ_calla(); 

    start();

    while(juego_activo) {


    	longitud=(mi_rand()%(maxNumNivel-minNumNivel))+minNumNivel;
        
        xil_printf("Generando secuencia: ");
        for(i = 0; i < longitud; i++) {
            secuencia[i] = mi_rand()%16; 
            xil_printf("%d ", secuencia[i]);
        }
        xil_printf("\r\n");

        
        set_rgb_color(0, 0, 0);
        limpiar_matriz();

        
        delay_game(10000000);

        for(i = 0; i < longitud; i++) {
            

            mostrar_caracter(secuencia[i],i);

            

            delay_game(6000000);
        }
        limpiar_matriz();

        
        xil_printf("Tu turno...\r\n");
        

        int fallo = 0;
        for(i = 0; i < longitud; i++) {
            
            u32 tecla_pulsada = esperar_tecla();

            xil_printf("Pulsado: %d (Esperado: %d)\r\n", tecla_pulsada, secuencia[i]);

            if (tecla_pulsada != secuencia[i]) {
                fallo = 1;
                break;
            }
        }

        
        limpiar_matriz();

        if (fallo) {
            
            set_rgb_color(255, 0, 0);
            xil_printf("Resultado: FALLO\r\n");
            efecto_derrota();
        } else {
            
            set_rgb_color(0, 255, 0);
            xil_printf("Resultado: VICTORIA\r\n");
            efecto_victoria();
        }

        
        delay_game(20000000);
    }

    Xil_DCacheDisable();
    Xil_ICacheDisable();
    return 0;
}