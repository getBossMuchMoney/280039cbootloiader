/*
 * UartFunction.h
 *
 *  Created on: 2024��12��17��
 *      Author: dell
 */

#ifndef MODULE_UARTFUNCTION_H_
#define MODULE_UARTFUNCTION_H_

#include "App.h"
#include "F28x_Project.h"

#define SCI_BUFF_SIZE       2100

#define SCI_NUM             2
#define SCI_RCV_TIMEOUT     5
#define AFTER_TX_FINISH_CNT 2

#define cUartTaskTimerEvt         0
#define cUartTaskSciaEvt          1
#define cUartTaskScibEvt          2
#define cUartTaskSciaForwEvt      3

#define mSciAEnableTxInt()          SciaRegs.SCICTL2.bit.TXINTENA=1
#define mSciADisableTxInt()         SciaRegs.SCICTL2.bit.TXINTENA=0
#define mSciBEnableTxInt()          ScibRegs.SCICTL2.bit.TXINTENA=1
#define mSciBDisableTxInt()         ScibRegs.SCICTL2.bit.TXINTENA=0
#define mSciCEnableTxInt()
#define mSciCDisableTxInt()

#define mSciATxData(x)              SciaRegs.SCITXBUF.bit.TXDT=x
#define mSciBTxData(x)              ScibRegs.SCITXBUF.bit.TXDT=x
#define mSciCTxData(x)

#define SCIA_RX_DATA                SciaRegs.SCIRXBUF.bit.SAR
#define SCIB_RX_DATA                ScibRegs.SCIRXBUF.bit.SAR
#define SCIC_RX_DATA

#define SCIA_RX_RDY_STATUS          SciaRegs.SCIRXST.bit.RXRDY
#define SCIB_RX_RDY_STATUS          ScibRegs.SCIRXST.bit.RXRDY
#define SCIC_RX_RDY_STATUS          0

#define SCIA_TX_RDY_STATUS          SciaRegs.SCICTL2.bit.TXRDY
#define SCIB_TX_RDY_STATUS          ScibRegs.SCICTL2.bit.TXRDY
#define SCIC_TX_RDY_STATUS          0


#define     cSciRxRdy                   0
#define     cSciRxBusy                  1

#define     cSciTxRdy                   0
#define     cSciTxBusy                  1


#define         cQBufNormal         0
#define         cQBufFull           1
#define         cQBufEmpty          2

#define         cQDiscard           0
#define         cQCoverFirst        1
#define         cQCoverLast         2

typedef struct
{
    uint16_t TXwait_tima;
    uint16_t TXwait_timb;
    uint16_t TXwait_timc;

    uint16_t timer_a;
    uint16_t timer_b;
    uint16_t timer_c;

    uint8_t afterTXa;
    uint8_t afterTXb;
    uint8_t afterTXc;

    uint8_t rcv_a;
    uint8_t rcv_b;
    uint8_t rcv_c;
} SCI_TIM;

typedef enum
{
    SCIA = 0,
    SCIB,
    SCIC,
} SCI_MODE;

typedef struct{
    void    *pIn;
    void    *pOut;
    void    *pStart;
    uint16_t    length;
    uint16_t    size;
    uint16_t  step;
}QUEUE;

typedef struct
{
    unsigned char   bTxStatus;
    uint16_t  wTxLength;
    unsigned char   *pbTx;
    uint16_t  *pwTx;
    QUEUE   *pqRx;
    unsigned char   bSciType;
    uint8_t u8BinaryMode;
} SciStruct;

void set_sciTim(SCI_MODE mod);
void sUartRxISR(SCI_MODE mod);
void sUartTxISR(SCI_MODE mod);
void SciQueueInit(SCI_MODE mod,uint8_t bType);
void sSplit(uint16_t wSendData);
uint8_t sUartWrite(SCI_MODE mod,uint8_t *pstart,uint16_t wLength);
uint8_t sUartWriteBinary(SCI_MODE mod,uint16_t *pstart,uint16_t wLength);
void UartSendWaveData(void);
void  sQInit(QUEUE *pq,void *start,uint16_t size,uint16_t AddrStep);
uint8_t sQDataIn(QUEUE  *pq,void *pdata,uint8_t option);
uint8_t sQDataOut(QUEUE *pq,void *pdata);
uint8_t sbSciGetRxRdy(uint8_t bSciID);
uint8_t sbGetSciRxRdy0(void);
uint8_t sbGetSciRxRdy1(void);
uint8_t sbGetSciRxRdy2(void);
uint8_t sbSciGetTxRdy(uint8_t bSciID);
uint8_t sbGetSciTxRdy0(void);
uint8_t sbGetSciTxRdy1(void);
uint8_t sbGetSciTxRdy2(void);

uint8_t sbSciGetRxData(uint8_t bSciID);
uint8_t sbGetSciRxData0(void);
uint8_t sbGetSciRxData1(void);
uint8_t sbGetSciRxData2(void);

void sSciTxData0(uint8_t bData);
void sSciTxData1(uint8_t bData);
void sSciTxData2(uint8_t bData);
void sSciTxData(uint8_t bSciID,uint8_t bData);

void check_sciTurntoRCV(void);

extern SCI_TIM sci_tim;

void sci_tim_check(SCI_MODE mod);
void get_scidata(SCI_MODE mod, uint8_t *pdata, uint16_t *psize);


#endif /* MODULE_UARTFUNCTION_H_ */
