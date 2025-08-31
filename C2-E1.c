/*Ejercicio 1: GPIO Configurado como Salida
 *  Una famosa empresa de calzados a incorporado a sus zapatillas 10 luces leds
 * comandadas por un microcontrolador LPC1769 y ha pedido a su grupo de
 * ingenieros que diseñen 2 secuencias de luces que cada cierto tiempo se vayan
 * intercalando (secuencia A - secuencia B- secuencia A- ... ). Como todavía no se
 * ha definido la frecuencia a la cual va a funcionar el CPU del microcontrolador,
 * las funciones de retardos que se incorporen deben tener como parámetros de
 * entrada variables que permitan modificar el tiempo de retardo que se vaya a
 * utilizar finalmente. Se pide escribir el código que resuelva este pedido,
 * considerando que los leds se encuentran conectados en los puertos P0,0 al
 * P0.9.
 */

#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>

// TODO: insert other include files here

// TODO: insert other definitions and declarations here

void delay(uint32_t tiempo);
void cfgPIN(void);
void setSalida(uint32_t secuencia);

uint32_t tiempo;
const uint32_t secuenciaA=0b0101010101;
const uint32_t secuenciaB=0b1010101010;


int main(void) {
	cfgPIN();
	uint32_t tiempo = 100000;
	uint32_t secuencia =secuenciaA;
    while(1) {
        setSalida(secuencia);
        delay(tiempo);
        if (secuencia==secuenciaA){
        	secuencia=secuenciaB;
        }else{
        	secuencia=secuenciaA;
        }
    }
    return 0 ;
}
void delay(uint32_t tiempo) {
    while(tiempo--) {
        __NOP(); // instrucción sin operación, opcional
    }
}
void cfgPIN(void) {
	LPC_PINCON->PINSEL0 &= ~(0x3FF);
	LPC_GPIO0-> FIO0DIR |= (0x000003FF);
}

void setSalida(secuencia){
	LPC_GPIO0->FIO0CLR =0x3FF;
	LPC_GPIO0->FIO0PIN |= secuencia;
}








