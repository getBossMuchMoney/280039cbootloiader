/*******************************************************************************
 * File Name: Gpio_User.c
 * Description: The GPIO initialization functions.
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "F28x_Project.h"
#include "Gpio_User.h"


void sGpioInit(void);

void sGpioInit(void)
{
    InitGpio(); //Reset the GPIO

    EALLOW;

#ifdef _LAUNCHXL_F28379D
//    GpioCtrlRegs.GPACSEL4.bit.GPIO31 = 1;   //Assign for CPU1 CLA control
//    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0;   // Configure GPIO34 as GPIO
//    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;    //output
//    GpioDataRegs.GPASET.bit.GPIO31 = 1;    //Set high;
    GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 0;   // Configure GPIO34 as GPIO
    GpioCtrlRegs.GPBDIR.bit.GPIO34 = 1;    //output
    GpioDataRegs.GPBSET.bit.GPIO34 = 1;    //Set high;
#endif

    //IP RELAY
//    GpioCtrlRegs.GPAMUX2.bit.GPIO22 = 0; //GPIO22 as GPIO
//    GpioCtrlRegs.GPADIR.bit.GPIO22 = 1;  //OUTPUT
//    GpioDataRegs.GPACLEAR.bit.GPIO22 = 1; //SET LOW
//
//    //IP SOFT RELAY
//    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0; //GPIO
//    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;  //OUTPUT
//    GpioDataRegs.GPACLEAR.bit.GPIO31 = 1; //SET LOW
//
//    //OP SOFT RELAY
//    GpioCtrlRegs.GPBMUX1.bit.GPIO40 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO40 = 1;  //OUTPUT
//    GpioDataRegs.GPBCLEAR.bit.GPIO40 = 1; //SET LOW
//
//    //OP RELAY
//    GpioCtrlRegs.GPBMUX1.bit.GPIO41 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO41 = 1;  //OUTPUT
//    GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1; //SET LOW
//
//    //PROTECT T1
//    GpioCtrlRegs.GPBMUX2.bit.GPIO59 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO59 = 0;  //INPUT
//    //PROTECT R2
//    GpioCtrlRegs.GPBMUX2.bit.GPIO60 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO60 = 0;  //INPUT
//    //PROTECT S2
//    GpioCtrlRegs.GPBMUX2.bit.GPIO61 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO61 = 0;  //INPUT
//
//
    //On board LED
    GpioCtrlRegs.GPAMUX1.bit.GPIO12 = 0; //GPIO
    GpioCtrlRegs.GPADIR.bit.GPIO12 = 1;  //OUTPUT
    GpioDataRegs.GPACLEAR.bit.GPIO12 = 1; //SET LOW
//
//
//
//    //Emergency stop
//    GpioCtrlRegs.GPBMUX1.bit.GPIO47 = 0; //GPIO
//    GpioCtrlRegs.GPBDIR.bit.GPIO47 = 0;  //INPUT

    EDIS;
}
