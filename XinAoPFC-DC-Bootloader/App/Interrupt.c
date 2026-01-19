/*******************************************************************************
 * File Name: Interrupt.c
 * Description: The interrupt ISR functions.
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "App.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "UartFunction.h"
#include "Common.h"
#include "Crc16.h"
#include "CanFunction.h"

interrupt void sADCA1_isr(void);
interrupt void sADCD1_isr(void);
interrupt void sRtosTimerInterruptIsr(void);
interrupt void sSciaRxIsr(void);
interrupt void sSciaTxIsr(void);

/*******************************************************************************
 * Function Name: sADCA1_isr
 * Description: The function is for PWM rectifier of PFC controller.
 *******************************************************************************/
#pragma CODE_SECTION(sRtosTimerInterruptIsr, ".TI.ramfunc");
interrupt void sRtosTimerInterruptIsr(void)
{
    timercnt++;
	check_sciTurntoRCV();
	sci_tim_check(SCIA);
	sci_tim_check(SCIB);
	sRTOSTimerTicker();

    //Reset the interrupt
//    CpuTimer0Regs.TCR.bit.TIF = 1;
    PieCtrlRegs.PIEACK.bit.ACK1 = 1;
}

interrupt void sSciaRxIsr(void)
{
    if(SciaRegs.SCIRXST.bit.RXERROR)    //soft reset sci module when errors exist
    {
        SciaRegs.SCICTL1.bit.SWRESET = 0;
        SciaRegs.SCICTL1.bit.SWRESET = 1;
    }
    else
    {

      sUartRxISR(SCIA);
      // Enable future SCIA RX (PIE Group 9) interrupts
      SciaRegs.SCIFFRX.bit.RXFFOVRCLR = 1;
//      SciaRegs.SCIFFRX.bit.RXFFINTCLR = 1;
      PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
    }
}

interrupt void sSciaTxIsr(void)
{

    sUartTxISR(SCIA);
    // Enable future SCIA TX (PIE Group 9) interrupts
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}


interrupt void sScibRxIsr(void)
{
    if(ScibRegs.SCIRXST.bit.RXERROR)    //soft reset sci module when errors exist
    {
        ScibRegs.SCICTL1.bit.SWRESET = 0;
        ScibRegs.SCICTL1.bit.SWRESET = 1;
    }
    else
    {

      sUartRxISR(SCIB);
      // Enable future SCIA RX (PIE Group 9) interrupts
      ScibRegs.SCIFFRX.bit.RXFFOVRCLR = 1;
//      ScibRegs.SCIFFRX.bit.RXFFINTCLR = 1;
      PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
    }
}

interrupt void sScibTxIsr(void)
{

    sUartTxISR(SCIB);
    // Enable future SCIA TX (PIE Group 9) interrupts
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}

CANID_UNION RXid;
CANID_UNION Textid;
interrupt void sCanAIsr(void)
{
    uint32_t status;
    CanPara_OP *pPara = &ParaCan;

    // Read the CAN interrupt status to find the cause of the interrupt
    status = CanaRegs.CAN_INT.all;
    // If the cause is a controller status interrupt, then get the status
    if (status == CAN_INT_INT0ID_STATUS)
    {
        status = CanaRegs.CAN_ES.all;
        // Check to see if an error occurred.
        if (((status & ~(CAN_STATUS_TXOK | CAN_STATUS_RXOK)) != 7) &&
            ((status & ~(CAN_STATUS_TXOK | CAN_STATUS_RXOK)) != 0))
        {
            // Set a flag to indicate some errors may have occurred.
            CanaRegs.CAN_CTL.bit.SWR = 0;
            CanaRegs.CAN_CTL.bit.SWR = 1;
        }
    }
    // Check if the cause is the transmit message object 1
    else
    {
        switch(status)
        {
        case CTRL_TX_OBJ:
        {
            can_opt.A_CTRL_TX_OK = 1;
            CanaRegs.CAN_IF1CMD.all = ((uint32_t)CAN_IF1CMD_CLRINTPND | (CTRL_TX_OBJ & CAN_IF1CMD_MSG_NUM_M));

        }break;

        case CTRL_RX_OBJ:
        {
          pPara->RXmod = CAN_A;
          pPara->RXobjID = CTRL_RX_OBJ;
          pPara->rxMsgType = CTRL;
          CAN_readMesID(pPara);
          RXid.IdFrame = pPara->rxMsgID;

          if((RXid.BIT.DesId & 0xC0) == 0)
          {
              if(RXid.BIT.FuncCode != RCV_DATA)
              {
                  enCanRXQueue();
                  sRTOSEventSendIsr(cPrioCan, cCanTaskActEvt);
              }
              else
              {
                  if(stCanIapOpt.u8FrameIndex == RXid.BIT.Index)
                  {
                      U8Array_TO_U16Array(pPara->rxmsgData,pstIapOpt->pBinDataBuff + stCanIapOpt.u16BuffIndex,8);
                      stCanIapOpt.u16BuffIndex += 4;
                      stCanIapOpt.u32DataSize += 8;
                      stCanIapOpt.u8FrameIndex++;

                  }
                  else
                  {
                      sRTOSEventSendIsr(cPrioCan, cCanTaskRcvErrEvt);
                  }
              }
          }
          else
          {
              if(RXid.BIT.FuncCode == RCV_DATA)
              {
                  if(stCanIapOpt.u8FrameIndex == RXid.BIT.Index)
                  {
                       memcpy(sciatxbuff + 6 + stCanIapOpt.u32DataSize,pPara->rxmsgData,8);
                       stCanIapOpt.u32DataSize += 8;
                       stCanIapOpt.u8FrameIndex++;
                  }
                  else
                  {
                      sRTOSEventSendIsr(cPrioCan, cCanTaskRcvErrEvt);
                  }

              }
              else
              {
                  enCanRXQueue();
                  sRTOSEventSendIsr(cPrioCan, cCanTaskForwEvt);
              }

          }
          CanaRegs.CAN_IF1CMD.all = ((uint32_t)CAN_IF1CMD_CLRINTPND | (CTRL_RX_OBJ & CAN_IF1CMD_MSG_NUM_M));
        }break;


        default:
        {}break;
        }
    }

    // Clear the global interrupt flag for the CAN interrupt line
    CanaRegs.CAN_GLB_INT_CLR.all |= 1;
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;

}

