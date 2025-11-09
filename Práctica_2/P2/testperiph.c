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
#include "xil_io.h"
#include <stdio.h>
#include "xparameters.h"
#include "xil_cache.h"
#include "sumador.h"
int main () 
{
   Xil_ICacheEnable();
   Xil_DCacheEnable();
   print("---Entering main---\n\r");

   SUMADOR_mWriteReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG0_OFFSET, 0x00000001);

   /* Modificamos los registros 1 y 2 */
   SUMADOR_mWriteReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG1_OFFSET, 0x0005);
   SUMADOR_mWriteReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG2_OFFSET, 0x0002);

   u32 data_read, varia;
   /* Leemos el contenido de los 3 registros */
   data_read= SUMADOR_mReadReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG0_OFFSET);
   xil_printf("valor del registro 0 = %d\n\r", data_read);
   data_read= SUMADOR_mReadReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG1_OFFSET);
   xil_printf("valor del registro 1 = %d\n\r", data_read);
   data_read= SUMADOR_mReadReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG2_OFFSET);
   xil_printf("valor del registro 2 = %d\n\r", data_read);

   /*Mostramos resul*/
   varia= SUMADOR_mReadReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
		   SUMADOR_S00_AXI_SLV_REG3_OFFSET);
   data_read=varia;
   while(varia==data_read){
	  // xil_printf("valor del registro 3 = %d\n\r",data_read);
	   data_read= SUMADOR_mReadReg(XPAR_SUMADOR_0_S00_AXI_BASEADDR,
			   SUMADOR_S00_AXI_SLV_REG3_OFFSET);
   }
   xil_printf("valor del registro 3 = %d\n\r",data_read);

   print("---Exiting main---\n\r");
   Xil_DCacheDisable();
   Xil_ICacheDisable();
   return 0;
}
