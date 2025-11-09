/*
 *
 * Xilinx, Inc.
 * XILINX IS PROVIDING THIS DESIGN, CODE, OR INFORMATION "AS IS" AS A 
 * COURTESY TO YOU.  BY PROVIDING THIS DESIGN, CODE, OR INFORMATION AS
 * ONE POSSIBLE   IMPLEMENTATION OF THIS FEATURE, APPLICATION OR 
 * STANDARD, XILINX IS MAKING NO REPRESENTATION THAT THIS IMPLEMENTATION 
 * IS FREE FROM ANY CLAIMS OF INFRINGEMENT, AND YOU ARE RESPONSIBLE 
 * FOR OBTAINING ANY RIGHTS YOU MAY REQUIRE FOR YOUR IMPLEMENTATION
 * XILINX EXPRESSLY DISCLAIMS ANY WARRANTY WHATSOEVER WITH RESPECT TO 
 * THE ADEQUACY OF THE IMPLEMENTATION, INCLUDING BUT NOT LIMITED TO 
 * ANY WARRANTIES OR REPRESENTATIONS THAT THIS IMPLEMENTATION IS FREE 
 * FROM CLAIMS OF INFRINGEMENT, IMPLIED WARRANTIES OF MERCHANTABILITY 
 * AND FITNESS FOR A PARTICULAR PURPOSE.
 */

/*
 * 
 *
 * This file is a generated sample test application.
 *
 * This application is intended to test and/or illustrate some 
 * functionality of your system.  The contents of this file may
 * vary depending on the IP in your system and may use existing
 * IP driver functions.  These drivers will be generated in your
 * SDK application project when you run the "Generate Libraries" menu item.
 *
 */

#include <stdio.h>
#include "xparameters.h"
#include "xil_cache.h"
#include "xgpio.h"
#include "gpio_header.h"
#include "xbasic_types.h"
#include "xstatus.h"

int getNumber() {
	Xuint8 byte;
	Xuint8 uartBuffer[16];
	Xboolean validNumber;
	int digitIndex;
	int digit, number, sign;
	int c;
	while (1) {
		byte = 0x00;
		digit = 0;
		digitIndex = 0;
		number = 0;
		validNumber = XTRUE;
//get bytes from uart until RETURN is entered
		while (byte != 0x0d) {
			byte = XUartLite_RecvByte(XPAR_AXI_UARTLITE_0_BASEADDR);
			uartBuffer[digitIndex] = byte;
			XUartLite_SendByte(XPAR_AXI_UARTLITE_0_BASEADDR, byte);
			digitIndex++;
		}
// Puede ser necesario a�adir un XUartLite_RecvByte(XPAR_RS232_UART_1_BASEADDR);
//despu�s de la lectura de la letra porque si no se queda el salto de l�nea en el buffer,
//dependiendo de la configuraci�n de la uart
//calculate number from string of digits
		for (c = 0; c < (digitIndex - 1); c++) {
			if (c == 0) {
//check if first byte is a "-"
				if (uartBuffer[c] == 0x2D) {
					sign = -1;
					digit = 0;
				}
//check if first byte is a digit
				else if ((uartBuffer[c] >> 4) == 0x03) {
					sign = 1;
					digit = (uartBuffer[c] & 0x0F);
				} else
					validNumber = XFALSE;
			} else {
//check byte is a digit
				if ((uartBuffer[c] >> 4) == 0x03) {
					digit = (uartBuffer[c] & 0x0F);
				} else
					validNumber = XFALSE;
			}
			number = (number * 10) + digit;
		}
		number *= sign;
		if (validNumber == XTRUE) {
			return number;
		}
		print("This is not a valid number.\n\r");
	}
}

int main() {
	Xil_ICacheEnable();
	Xil_DCacheEnable();
	print("---Entering main---\n\r");

	/*
	 * Peripheral SelfTest will not be run for axi_uartlite_0
	 * because it has been selected as the STDOUT device
	 */

	print("\r\nRunning GpioOutputExample() for axi_gpio_0...\r\n");
	volatile int Delay;
	u32 LedBit;
	u32 LedLoop;
	int Status;
	XGpio Gpio;
	u32 DataRead;
	/* Initialize the GPIO driver so that it's ready to use,
	 specify the device ID that is generated in xparameters.h */
	Status = XGpio_Initialize(&Gpio, XPAR_AXI_GPIO_0_DEVICE_ID);
	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}


	Xuint8 opcion;

	while (1) {

		xil_printf("---MENU--- \n \r");
		xil_printf(
				" a.- Introducir primer operando y visualizarlo en los leds y en la pantalla \n \r");
		xil_printf(
				" b.- Introducir segundo operando y visualizarlo en los leds y en la pantalla \n \r");
		xil_printf(
				" c.- Sumar y visualizar el resultado en los leds y en la pantalla \n \r");
		xil_printf(
				" d.- Restar y visualizar el resultado en los leds y en la pantalla \n \r");
		xil_printf(
						" e. -Lectura de switches \n \r");


		opcion = XUartLite_RecvByte(XPAR_AXI_UARTLITE_0_BASEADDR);

		char caracter = (char) opcion;
		xil_printf("%c", caracter);
		Xuint8 op2;
		Xuint8 op1;
		switch (caracter) {
		case 'a':
			xil_printf("caso a \n \r");
			xil_printf("Introduce digito:  \n \r");
			op1 = getNumber();
			//op1 = op1 - (Xuint8) '0';
			xil_printf("el digito es: %d \n \r", op1);
			XGpio_DiscreteWrite(&Gpio, 1, (u32) op1);
			break;
		case 'b':
			xil_printf("caso b \n \r");
			xil_printf("Introduce digito:  \n \r");
			op2 = getNumber();
			//op2 = op2 - (Xuint8) '0';
			xil_printf("el digito es: %d \n \r", op2);
			XGpio_DiscreteWrite(&Gpio, 1, (u32) op2);
			break;
		case 'c':
			xil_printf("Resultado de la suma: \n \r");

			if ((op1 != NULL) && (op2 != NULL)) {

				XGpio_DiscreteWrite(&Gpio, 1, (u32) op1 + op2);
				xil_printf("El resultado es: %d \n \r", op1 + op2);
			}
			break;
		case 'd':
			xil_printf("Resultado de la resta: \n \r");
			if ((op1 != NULL) && (op2 != NULL)) {
				XGpio_DiscreteWrite(&Gpio, 1, (u32) op1 - op2);
				xil_printf("El resultado es: %d \n \r", op1 - op2);
			}
			break;
		case 'e':
			xil_printf("Leyendo de los switches... \n \r");
			Xuint32 data =XGpio_DiscreteRead(&Gpio, 2);
			XGpio_DiscreteWrite(&Gpio, 1, (u32) data);
			xil_printf("El resultado es: %d \n \r", data);

			break;
		default:
			xil_printf(
					"---OPCION INVALIDA------");
			break;
		}
	}

	print("---Exiting main---\n\r");
	Xil_DCacheDisable();
	Xil_ICacheDisable();
	return 0;
}
