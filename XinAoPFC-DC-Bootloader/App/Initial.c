/*******************************************************************************
 * File Name: Initial.c
 * Description: The MCU initialization functions.
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "App.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "Common.h"
#include "Sci_User.h"
#include "UartFunction.h"
#include "Can_User.h"

//static void setupTimer0( void );
void sMcuInitial(void);
void sEnableINT(void);
void sCpuTimerInit(void);


void sMcuInitial(void)
{
   //Config the PLL, FLASH,
   InitSysCtrl();
   InitPieCtrl();
   //DELAY_US(1000);
   sGpioInit();
   sCpuTimerInit();
   sSciInit();
   sCanAInit();
   sEnableINT();


}


/******************************************************************************
 * Function Name: sCpuTimerInit
 * Description: The CPU timer0 initialization for system time-ticker
 * Input: None
 * Output: None
 * Return: None
 * ***************************************************************************/
void sCpuTimerInit(void)
{
    CpuTimer0Regs.PRD.all =  120000;     // A tasks
    CpuTimer0Regs.TCR.bit.TIF = 0x01;   //Clear the CpuTimer0 Interrupt Flag
    CpuTimer0Regs.TCR.bit.TIE = 0x01;   //Enable the CpuTimer0 Interrupt
}



void sEnableINT(void)
{
    IER = 0x0000;
    IFR = 0x0000;

    InitPieVectTable();

    //Interrupt vector table initialization
    EALLOW;
    PieVectTable.TIMER0_INT = &sRtosTimerInterruptIsr; //function for TIMER0_INT
    PieVectTable.SCIA_RX_INT = &sSciaRxIsr;
    PieVectTable.SCIA_TX_INT = &sSciaTxIsr;
    PieVectTable.SCIB_RX_INT = &sScibRxIsr;
    PieVectTable.SCIB_TX_INT = &sScibTxIsr;
    PieVectTable.CANA0_INT = &sCanAIsr;
    EDIS;

    PieCtrlRegs.PIEIER1.bit.INTx7 = 1;      //TIMER0 interrupt
    PieCtrlRegs.PIEIER9.bit.INTx1 = 1;      //SCIA RX
    PieCtrlRegs.PIEIER9.bit.INTx2 = 1;      //SCIA TX
    PieCtrlRegs.PIEIER9.bit.INTx3 = 1;      //SCIB RX
    PieCtrlRegs.PIEIER9.bit.INTx4 = 1;      //SCIB TX
    PieCtrlRegs.PIEIER9.bit.INTx5 = 1;      //CANA INTERR0
    PieCtrlRegs.PIEACK.all = 0xFFFF;


    IER |= (M_INT1 | M_INT11 | M_INT9); //Enable group 1 interrupts
//    EINT;          //Enable global interrupt
//    ERTM;
}



