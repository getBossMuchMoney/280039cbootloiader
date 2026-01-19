/*
 * UartFunction.c
 *
 *  Created on: 2024��12��17��
 *      Author: dell
 */
#include "App.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "Sci_User.h"
#include "string.h"
#include "UartFunction.h"


uint8_t Uart_RX_buff[SCI_NUM][SCI_BUFF_SIZE] = {0};
SciStruct   UartList[SCI_NUM];
QUEUE       UartRX_QList[SCI_NUM];
uint8_t u8SendHighHalfByte,u8Word_H,u8Word_L= 0;


SCI_TIM sci_tim = {
    .timer_a = 0,
    .timer_b = 0,
    .timer_c = 0,
    .rcv_a = 0,
    .rcv_b = 0,
    .rcv_b = 0,
};


void sQInit(QUEUE *pq,void *start,uint16_t size,uint16_t AddrStep)
{
    pq->pIn = start;
    pq->pOut = start;
    pq->pStart = start;
    pq->length = 0;
    pq->size = size;
    pq->step = AddrStep;
}

void SciQueueInit(SCI_MODE mod,uint8_t bType)
{
    SciStruct   *pSci;
    QUEUE       *pQ;

    pSci =&UartList[mod];

    pSci->pqRx =&UartRX_QList[mod];
    pQ = pSci->pqRx;
    sQInit(pQ,Uart_RX_buff[mod],SCI_BUFF_SIZE,sizeof(Uart_RX_buff[mod][0]));

    pSci->bTxStatus = cSciTxRdy;
    pSci->wTxLength = 0;

    pSci->bSciType = bType;


}


uint8_t sQDataOut(QUEUE *pq,void *pdata)
{
    uint16_t uwAddrStep,uwCnt;

    uwAddrStep = pq->step;
    if(pq->length == 0)
    {
        return(cQBufEmpty);
    }
    //*pdata = *pq->pOut;
    for(uwCnt = 0;uwCnt < uwAddrStep;uwCnt++)
    {
        *(((uint8_t *)pdata + uwCnt)) = *(((uint8_t *)(pq->pOut) + uwCnt));
    }

    pq->length--;

    if((uint8_t *)pq->pOut == ((uint8_t *)pq->pStart + (pq->size- 1) * uwAddrStep))
    {
        pq->pOut = pq->pStart;
    }
    else
    {
        pq->pOut = (uint8_t *)pq->pOut + uwAddrStep;
    }
    return(cQBufNormal);
}


uint8_t sQDataIn(QUEUE  *pq,void *pdata,uint8_t option)
{

    uint16_t uwAddrStep,uwCnt;
    uint8_t *pubTemp;

    uwAddrStep = pq->step;
    if(pq->length == pq->size)
    {
        if(option == cQCoverFirst)
        {
            //*(pq->pIn) = data;
            for(uwCnt = 0;uwCnt < uwAddrStep;uwCnt++)
            {
                *((uint8_t *)pq->pIn + uwCnt) = *((uint8_t *)pdata + uwCnt);
            }
            if((uint8_t *)pq->pIn == ((uint8_t *)pq->pStart + (pq->size-1) * uwAddrStep))
            {
                pq->pIn = pq->pStart;
            }
            else
            {
                pq->pIn = (uint8_t *)pq->pIn + uwAddrStep;
            }
            pq->pOut = pq->pIn;
        }
        else if(option == cQCoverLast)
        {
            if(pq->pIn == pq->pStart)
            {
                //*(pq->pStart + (pq->size - 1)) = data;
                pubTemp = (uint8_t *)pq->pStart + (pq->size - 1) * uwAddrStep;
                for(uwCnt = 0;uwCnt < uwAddrStep;uwCnt++)
                {
                    *(pubTemp+ uwCnt) = *((uint8_t *)pdata + uwCnt);
                }
            }
            else
            {
                //*(pq->pIn - 1) = data;
                pubTemp = (uint8_t *)pq->pIn - uwAddrStep;
                for(uwCnt = 0;uwCnt < uwAddrStep;uwCnt++)
                {
                    *(pubTemp+ uwCnt) = *((uint8_t *)pdata + uwCnt);
                }
            }
        }
        return(cQBufFull);
    }
    else
    {
        //*(pq->pIn) = data;
        for(uwCnt = 0;uwCnt < uwAddrStep;uwCnt++)
        {
            *((uint8_t *)pq->pIn + uwCnt) = *((uint8_t *)pdata + uwCnt);
        }
        pq->length++;
        if((uint8_t *)pq->pIn == (uint8_t *)pq->pStart + (pq->size - 1) * uwAddrStep)
        {
            pq->pIn = pq->pStart;
        }
        else
        {
            pq->pIn = (uint8_t *)pq->pIn + uwAddrStep;
        }
        return(cQBufNormal);
    }
}

uint8_t sbGetSciTxRdy0(void)
{
    if(SCIA_TX_RDY_STATUS == 1)
    {
        return(cSciTxRdy);
    }
    else
    {
        return(cSciTxBusy);
    }
}

uint8_t sbGetSciTxRdy1(void)
{
    if(SCIB_TX_RDY_STATUS == 1)
    {
        return(cSciTxRdy);
    }
    else
    {
        return(cSciTxBusy);
    }
}

uint8_t sbGetSciTxRdy2(void)
{
    if(SCIC_TX_RDY_STATUS == 1)
    {
        return(cSciTxRdy);
    }
    else
    {
        return(cSciTxBusy);
    }
}




uint8_t sbSciGetTxRdy(uint8_t bSciID)
{
    switch(bSciID)
    {
        case 0:
            return(sbGetSciTxRdy0());
            //break;
        case 1:
            return(sbGetSciTxRdy1());
            //break;
        case 2:
            return(sbGetSciTxRdy2());
            //break;
        default:
            break;
    }
    return(0);
}


uint8_t sbGetSciRxRdy0(void)
{
    if(SCIA_RX_RDY_STATUS == 1)
    {
        return(cSciRxRdy);
    }
    else
    {
        return(cSciRxBusy);
    }
}

uint8_t sbGetSciRxRdy1(void)
{
    if(SCIB_RX_RDY_STATUS == 1)
    {
        return(cSciRxRdy);
    }
    else
    {
        return(cSciRxBusy);
    }
}

uint8_t sbGetSciRxRdy2(void)
{
    if(SCIC_RX_RDY_STATUS == 1)
    {
        return(cSciRxRdy);
    }
    else
    {
        return(cSciRxBusy);
    }
}


uint8_t sbSciGetRxRdy(uint8_t bSciID)
{
    switch(bSciID)
    {
        case 0:
            return(sbGetSciRxRdy0());
            //break;
        case 1:
            return(sbGetSciRxRdy1());
            //break;
        case 2:
            return(sbGetSciRxRdy2());
            //break;
        default:
            break;
    }
    return(0);
}


void sSciTxData0(uint8_t bData)
{
    //LL_USART_ClearFlag_TC(USART2);
    m485_TX1_EN();
    mSciAEnableTxInt();
    mSciATxData(bData);
}

void sSciTxData1(uint8_t bData)
{
    m485_TX2_EN();
    mSciBEnableTxInt();
    mSciBTxData(bData);
}

void sSciTxData2(uint8_t bData)
{
    m485_TX3_EN();
    mSciCEnableTxInt();
    mSciCTxData(bData);
}


uint8_t sbGetSciRxData0(void)
{
    return(SCIA_RX_DATA);
}

uint8_t sbGetSciRxData1(void)
{
    return(SCIB_RX_DATA);
}

uint8_t sbGetSciRxData2(void)
{
    return 0;
}



uint8_t sbSciGetRxData(uint8_t bSciID)
{
    switch(bSciID)
    {
        case 0:
            return(sbGetSciRxData0());
            //break;
        case 1:
            return(sbGetSciRxData1());
            //break;
        case 2:
            return(sbGetSciRxData2());
            //break;
        default:
            break;
    }
    return(0);
}


void sSciTxData(uint8_t bSciID,uint8_t bData)
{
    switch(bSciID)
    {
        case 0:
            sSciTxData0(bData);
            break;
        case 1:
            sSciTxData1(bData);
            break;
        case 2:
            sSciTxData2(bData);
            break;
        default:
            break;
    }
}


void sUartRxISR(SCI_MODE mod)
{
    SciStruct       *psci;
    QUEUE           *pq;
    uint8_t data = 0;

    psci =&UartList[mod];
    pq = psci->pqRx;

    if(sbSciGetRxRdy(mod) == cSciRxRdy)  // confirm recerve finished
    {
        //sSciResetRx(mod);
        data = sbSciGetRxData(mod);
        set_sciTim(mod);
        if(sQDataIn(pq,&data,cQCoverLast) == cQBufFull)
        {
            sRTOSEventSendIsr(cPrioUart, cUartTaskSciaEvt + mod);
        }
    }
}

void sUartTxISR(SCI_MODE mod)
{
        SciStruct       *psci;

        psci =&UartList[mod];

        if(sbSciGetTxRdy(mod) == cSciTxRdy)
        {
            //sSciResetTx(mod);
            if(psci->wTxLength == 0)
            {
                psci->u8BinaryMode = 0;
                psci->bTxStatus = cSciTxRdy;
                *((uint16_t *)(&sci_tim.afterTXa + mod)) = 1;
                *((uint16_t *)(&sci_tim.TXwait_tima + mod)) = AFTER_TX_FINISH_CNT;

                switch (mod)
                {
                  case SCIA:
                  {
                      mSciADisableTxInt();
                  }
                   break;

                  case SCIB:
                  {
                      mSciBDisableTxInt();
                  }
                  break;


                  default:
                  {}break;
                }

            }
            else
            {
                if(psci->u8BinaryMode == 0)
                {
                    sSciTxData(mod,*(psci->pbTx));
                    (psci->pbTx)++;
                    (psci->wTxLength)--;
                }
                else    // sent 16-bit data in binary mode
                {
                    if(u8SendHighHalfByte == 1)  // low byte to be sent
                    {
                        sSciTxData(mod,u8Word_L);
                        u8SendHighHalfByte = 0;
                        (psci->pwTx)++;
                        (psci->wTxLength)--;
                    }
                    else    // high byte to be sent
                    {
                        sSplit(*(psci->pwTx));
                        u8SendHighHalfByte = 1;
                        sSciTxData(mod,u8Word_H);
                    }
                }
            }
        }
}



void sSplit(uint16_t wSendData)
{
    u8Word_H = (uint8_t)(wSendData >> 8);
    u8Word_L = (uint8_t)(wSendData & 0x00FF);
}


uint8_t sUartWrite(SCI_MODE mod,uint8_t *pstart,uint16_t wLength)
{
    SciStruct       *psci;

    psci =&UartList[mod];

    if (*((uint8_t *)(&sci_tim.rcv_a + mod)) == 1)
    {
        return cSciRxBusy; // sci recieve busy
    }

    if(psci->bTxStatus == cSciTxBusy)
    {
        return(cSciTxBusy);
    }

    DINT;
    psci->pbTx = pstart;
    psci->wTxLength = wLength;
    psci->bTxStatus = cSciTxBusy;

    sSciTxData(mod,*(psci->pbTx));
    (psci->pbTx)++;
    (psci->wTxLength)--;
    EINT;

    return(cSciTxRdy);
}


uint8_t sUartWriteBinary(SCI_MODE mod,uint16_t *pstart,uint16_t wLength)
{
    SciStruct       *psci;

    psci =&UartList[mod];

    if (*((uint8_t *)(&sci_tim.rcv_a + mod)) == 1)
    {
        return cSciRxBusy; // sci recieve busy
    }

    if(psci->bTxStatus == cSciTxBusy)
    {
        return(cSciTxBusy);
    }

    DINT;
    psci->u8BinaryMode = 1;
    psci->pwTx = pstart;
    psci->wTxLength = wLength;
    psci->bTxStatus = cSciTxBusy;
    //split
    sSplit(*(psci->pwTx));
    u8SendHighHalfByte = 1;
    sSciTxData(mod,u8Word_H);
    EINT;
    return(cSciTxRdy);
}




void sci_tim_check(SCI_MODE mod)
{
    if (*((uint16_t *)(&sci_tim.timer_a + mod)) > 0)
    {
        (*((uint16_t *)(&sci_tim.timer_a + mod)))--;
    }
    else
    {
        if (1 == *((uint16_t *)(&sci_tim.rcv_a + mod)))
        {
            *((uint16_t *)(&sci_tim.rcv_a + mod)) = 0;
            sRTOSEventSendIsr(cPrioUart, cUartTaskSciaEvt + mod);
        }
    }
}


void get_scidata(SCI_MODE mod, uint8_t *pdata, uint16_t *psize)
{

    uint16_t i = 0;

    QUEUE           *pq;
    SciStruct       *psci;

    psci =&UartList[mod];
    pq=psci->pqRx;
    *psize = pq->length;
    for(i = 0; i < (*psize);i++)
    {
       sQDataOut(pq,pdata + i);
    }

}

void set_sciTim(SCI_MODE mod)
{
    *((uint16_t *)((&sci_tim.timer_a) + mod)) = SCI_RCV_TIMEOUT;
    *((uint16_t *)((&sci_tim.rcv_a) + mod)) = 1;
}


void check_sciTurntoRCV(void)
{
    if (sci_tim.afterTXa == 1)
    {
        if (sci_tim.TXwait_tima != 0)
        {
            sci_tim.TXwait_tima--;
        }
        else
        {
            sci_tim.afterTXa = 0;
            m485_RX1_EN();
        }
    }

    if (sci_tim.afterTXb == 1)
    {
        if (sci_tim.TXwait_timb != 0)
        {
            sci_tim.TXwait_timb--;
        }
        else
        {
            sci_tim.afterTXb = 0;
            m485_RX2_EN();
        }
    }

    if (sci_tim.afterTXc == 1)
    {
        if (sci_tim.TXwait_timc != 0)
        {
            sci_tim.TXwait_timc--;
        }
        else
        {
            sci_tim.afterTXc = 0;
            m485_RX3_EN();
        }
    }
}



