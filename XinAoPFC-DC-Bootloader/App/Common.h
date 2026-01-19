/*=============================================================================*
 *         Copyright(c) 2023-2043, LyRectifier Co., Ltd.
 *                          ALL RIGHTS RESERVED
 *
 *  PRODUCT  : Pulse150_450A_4out
 *
 *  FILENAME : Common.h
 *  PURPOSE  :
 *  AUTHOR   : liusj
 *  HISTORY  :
 *  DATE            VERSION        AUTHOR            NOTE
 *  2023��12��28��       V1.0                          Created.
 *
 *============================================================================*/
#ifndef APP_COMMON_H_
#define APP_COMMON_H_

/********************************************************************************
*include header file                              *
********************************************************************************/
#include "F28x_Project.h"
#include "hw_types.h"
#include "Sci_User.h"
#include "UartFunction.h"
/********************************************************************************
*const define                               *
********************************************************************************/

#define cIapTaskTimerEvt 0
#define cIapTaskActEvt 1


#define    cIapWait   0
#define    cIapErase  1
#define    cIapFlash  2
#define    cIapFault  3
#define    cIapLoadApp 4

#define cIapByUart  1
#define cIapByCan   2


#define cFlashOK  0
#define cCrcErr  1
#define cIndexErr 2
#define cLengthErr 3
#define cFlashErr 4

#define  cCanBase    CAN_A


typedef enum
{
    START_BOOT = 0x09,
    START_IAP = 0x19,
    ERASE_CMD = 0x29,
    RCV_DATA = 0x39,
    FLASH_CMD = 0x49,
    END_IAP = 0x59

}CAN_FUNCCODE;

typedef enum
{
   CANIAP_CHECK_OK = 0,
   CANIAP_CHECK_ERR = 1,
   CANIAP_INDEX_ERR = 2,
}CAN_IAP_ERRCODE;

typedef struct
{
    uint32_t u32FWSize;
    uint32_t flashaddr;
    uint16_t *pBinDataBuff;
    uint16_t u16FlashSize;
    uint8_t u8IapWay;
    uint8_t u8EraseFlag;
    uint8_t u8IapSta;
    uint8_t u8boot;
    uint8_t u8index;
    uint8_t u8errcnt;
    uint8_t u8Finish;
    uint16_t u16Timercnt;
    SCI_MODE sci;
}Iap_Para;

typedef union {
    uint32_t IdFrame;
    struct {
        uint32_t SrcId:8;
        uint32_t DesId:8;
        uint32_t FuncCode:7;
        uint32_t AckSts:2;
        uint32_t Index:4;
        uint32_t Resv:3;
    }BIT;
}CANID_UNION;

typedef struct {
    CANID_UNION CanId;
    uint16_t    u8_CanData[8];
}CAN_FRAME;

typedef struct
{
    uint32_t u32DataSize;
    uint16_t u16BuffIndex;
    uint8_t u8FrameIndex:4;
}CanIapOpt;

void AddressCheck(void);
extern uint8_t sciatxbuff[2100];
extern CAN_FRAME stCanTxbuff;
extern CAN_FRAME stCanRxbuff;
extern CanIapOpt stCanIapOpt;
extern uint8_t device_id;
extern Iap_Para *pstIapOpt;
extern uint32_t u32BinSize,u32BinCrc16;
void sIapEnRespond(Iap_Para *pOpt);
extern int16_t sParaCanWrite(uint16_t u16_CanBase,uint8_t *pdata,uint32_t txmsgID);
extern void sEraseRespond(Iap_Para *pOpt,uint8_t sta);
extern void sFlashRespond(Iap_Para *pOpt,uint8_t sta);
extern void sFlashDoneRespond(Iap_Para *pOpt,uint8_t sta);
void PfcBoot(void);
void PfcIap(void);
void PfcErase(void);
void PfcFlash(void);
void PfcFlashDone(void);
void PfcSetBandRate(BAND_CONFIG cmd);
#endif /* APP_COMMON_H_ */
