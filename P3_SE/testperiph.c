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
#include "teclado.h"
#include "rgb.h"
int main () 
{
   Xil_ICacheEnable();
   Xil_DCacheEnable();
   print("---Entering main---\n\r");

   /*
    * Peripheral SelfTest will not be run for axi_uartlite_0
    * because it has been selected as the STDOUT device
    */
   //xil_print("Test para el keypad");
   u32 Reg32Value,TeclaOld;
   Reg32Value = TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR,TECLADO_S00_AXI_SLV_REG0_OFFSET);
   xil_printf(" Se ha leido %d del registro 0 del teclado \n\r" , Reg32Value );
   TECLADO_mWriteReg(XPAR_TECLADO_0_S00_AXI_BASEADDR,TECLADO_S00_AXI_SLV_REG0_OFFSET,0x00000000);
   TeclaOld = Reg32Value ;
   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,255);
   while(1){
	   Reg32Value = TECLADO_mReadReg(XPAR_TECLADO_0_S00_AXI_BASEADDR, TECLADO_S00_AXI_SLV_REG0_OFFSET);
	   if ( Reg32Value != TeclaOld ) {
	   xil_printf (" Se ha leido %d del registro 0 del teclado \n\r" , Reg32Value );
	   TeclaOld = Reg32Value ;

	   switch(Reg32Value){
	   case 1:
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG0_OFFSET,255);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG1_OFFSET,0);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,0);

		      break;
	   case 2:
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG1_OFFSET,255);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG0_OFFSET,0);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,0);
	  		   break;
	   case 3:
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,255);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG1_OFFSET,0);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG0_OFFSET,0);
	  		   break;
	   case 4:
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG0_OFFSET,255);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG1_OFFSET,255);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,255);
	  		   break;
	   case 0:
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG0_OFFSET,0);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG1_OFFSET,0);
		   RGB_mWriteReg(XPAR_RGB_0_S00_AXI_BASEADDR,RGB_S00_AXI_SLV_REG2_OFFSET,0);
	  		   break;
	   default:
		   break;
	   }
	   }
   }
   print("---Exiting main---\n\r");
   Xil_DCacheDisable();
   Xil_ICacheDisable();
   return 0;
}
