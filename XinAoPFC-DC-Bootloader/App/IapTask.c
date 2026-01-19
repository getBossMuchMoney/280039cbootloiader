/*
 * IapTask.c
 *
 *  Created on: 2025��3��17��
 *      Author: Dell
 */
#include "App.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "string.h"
#include "Can_User.h"
#include "IapTask.h"
#include "flasherase.h"
#include "flashprogram.h"
#include "flashinit.h"
#include "Common.h"
#include "UartFunction.h"
#include "flash_programming_f28003x.h"
#include "flashread.h"
#include "Crc16.h"

uint8_t device_id = 1;
uint16_t u16iapbuff[1024] = {0};
uint16_t txbuff[10] = {0};
uint32_t u32BinSize = 0,u32BinCrc16 = 0;

U_AppSta AppSta =
{
 .buff = {0},

};


Iap_Para stIapPara = {
     .u32FWSize = 0,
     .flashaddr = ADDR_APP,
     .pBinDataBuff = u16iapbuff,
     .u16FlashSize = 0,
     .u8IapWay = 0,
     .u8EraseFlag = 0,
     .u8IapSta = IAP_WAIT,
     .u8boot = 0,
     .u8index = 0,
     .u8errcnt = 0,
     .u8Finish = 0,
     .u16Timercnt = 0,
};

Iap_Para *pstIapOpt = &stIapPara;

void sAllInBoot(void);

void sAllInBoot(void)
{
    txbuff[0] = 's';
    txbuff[1] = 't';
    txbuff[2] = 'o';
    txbuff[3] = 'p';
    sUartWrite(SCIB,txbuff,4);
}


void sIapEnRespond(Iap_Para *pOpt)
{
    uint16_t crc16 = 0;
    if(pOpt->u8IapWay == cIapByUart)
    {
        txbuff[0] = 'i';
        txbuff[1] = 'a';
        txbuff[2] = 'p';
        txbuff[3] = device_id;
        crc16 = CRC16(txbuff, 4);
        txbuff[4] = crc16 & 0xFF;
        txbuff[5] = crc16 >> 8;
        sUartWrite(pOpt->sci,txbuff,6);
    }
    else if(pOpt->u8IapWay == cIapByCan)
    {
        stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
        stCanTxbuff.CanId.BIT.SrcId = 0x01;
        stCanTxbuff.CanId.BIT.DesId = stCanRxbuff.CanId.BIT.SrcId;
        stCanTxbuff.CanId.BIT.FuncCode = START_IAP;
        memset(stCanTxbuff.u8_CanData,0,8);
        sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
    }
}

void sEraseRespond(Iap_Para *pOpt,uint8_t sta)
{
    uint16_t crc16 = 0;
    if(pOpt->u8IapWay == cIapByUart)
    {
        txbuff[0] = 'e';
        txbuff[1] = 'r';
        txbuff[2] = 'a';
        txbuff[3] = 's';
        txbuff[4] = 'e';
        txbuff[5] = device_id;
        txbuff[6] = sta;
        crc16 = CRC16(txbuff, 7);
        txbuff[7] = crc16 & 0xFF;
        txbuff[8] = crc16 >> 8;
        sUartWrite(pOpt->sci,txbuff,9);
    }
    else if(pOpt->u8IapWay == cIapByCan)
    {
        stCanTxbuff.CanId.BIT.AckSts = sta;
        stCanTxbuff.CanId.BIT.SrcId = 0x01;
        stCanTxbuff.CanId.BIT.DesId = stCanRxbuff.CanId.BIT.SrcId;
        stCanTxbuff.CanId.BIT.FuncCode = ERASE_CMD;
        memset(stCanTxbuff.u8_CanData,0,8);
        sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);

    }

}

void sFlashRespond(Iap_Para *pOpt,uint8_t sta)
{
    uint16_t crc16 = 0;
    if(pOpt->u8IapWay == cIapByUart)
    {
        txbuff[0] = 0x55;
        txbuff[1] = 0xaa;
        txbuff[2] = device_id;
        txbuff[3] = pOpt->u8index;
        txbuff[4] = sta;
        crc16 = CRC16(txbuff, 5);
        txbuff[5] = crc16 & 0xFF;
        txbuff[6] = crc16 >> 8;
        sUartWrite(pOpt->sci,txbuff,7);

    }
    else if(pOpt->u8IapWay == cIapByCan)
    {
        stCanTxbuff.CanId.BIT.AckSts = sta;
        stCanTxbuff.CanId.BIT.SrcId = 0x01;
        stCanTxbuff.CanId.BIT.DesId = stCanRxbuff.CanId.BIT.SrcId;
        stCanTxbuff.CanId.BIT.FuncCode = FLASH_CMD;
        memset(stCanTxbuff.u8_CanData,0,8);
        sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
    }

}

void sFlashDoneRespond(Iap_Para *pOpt,uint8_t sta)
{
    uint16_t crc16 = 0;
    if(pOpt->u8IapWay == cIapByUart)
    {
        txbuff[0] = 'd';
        txbuff[1] = 'o';
        txbuff[2] = 'n';
        txbuff[3] = 'e';
        txbuff[4] = device_id;
        txbuff[5] = sta;
        crc16 = CRC16(txbuff, 6);
        txbuff[6] = crc16 & 0xFF;
        txbuff[7] = crc16 >> 8;
        sUartWrite(pOpt->sci,txbuff,8);
    }
    else if(pOpt->u8IapWay == cIapByCan)
    {
        stCanTxbuff.CanId.BIT.AckSts = sta;
        stCanTxbuff.CanId.BIT.SrcId = 0x01;
        stCanTxbuff.CanId.BIT.DesId = stCanRxbuff.CanId.BIT.SrcId;
        stCanTxbuff.CanId.BIT.FuncCode = END_IAP;
        memset(stCanTxbuff.u8_CanData,0,8);
        sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
    }
}

void sIapTask(void)
{
    int8_t flash_sta = 0;
    uint16_t event = 0;
    uint32_t addr = 0,i = 0;
    uint16_t buff[8] = {0};
    event = suwRTOSGetEvent(cIapPara);   // Get the current task event
    U_AppSta mAppCheck = {0};


    if(event & ((uint16_t)1 << cIapTaskTimerEvt))
    {
        mOnBoardLed_Toggle();
    }

    if((event & ((uint16_t)1 << cIapTaskTimerEvt)) || (event & ((uint16_t)1 << cIapTaskActEvt)))
    {
    switch(pstIapOpt->u8IapSta)
    {

    case IAP_WAIT:
    {
        if (event & ((uint16_t)1 << cIapTaskTimerEvt))
        {
            if(pstIapOpt->u8boot == 0)
            {
                pstIapOpt->u16Timercnt++;
            }
        }

        if(pstIapOpt->u16Timercnt >= c10sTimer)
        {
            pstIapOpt->u16Timercnt = 0;
            flashRead(Btwo_Sector15_start,(uint32_t*)mAppCheck.buff,4);
            if((mAppCheck.Para.u32AppCrc != 0xFFFFFFFF) && (mAppCheck.Para.u32AppCrc != 0) && (mAppCheck.Para.u32AppSize != 0xFFFFFFFF) && (mAppCheck.Para.u32AppSize != 0))
            {
               addr = ADDR_APP;
               crc16_reset();
               for(i = 0;i < (mAppCheck.Para.u32AppSize >> 4);i++)
               {
                  flashRead(addr,(uint32_t*)buff,4);
                  crc16_update_u16Array(buff,8);
                  addr+=8;
               }
               if(crc16_finalize() == mAppCheck.Para.u32AppCrc)
               {
                   pstIapOpt->u8IapSta = IAP_LOADAPP;
               }
               else
               {
                   pstIapOpt->u8boot = 1;
               }
            }
            else
            {
               pstIapOpt->u8boot = 1;
            }
        }

        if(pstIapOpt->u8EraseFlag)
        {
            pstIapOpt->u16Timercnt = 0;
            pstIapOpt->u8IapSta = IAP_ERASE;
        }

    }break;

    case IAP_ERASE:
    {
        if (event & ((uint16_t)1 << cIapTaskTimerEvt))
        {
            pstIapOpt->u16Timercnt++;
        }

        if((pstIapOpt->u16Timercnt >= c5sTimer) || (pstIapOpt->u8errcnt > 2))
        {
            pstIapOpt->u8errcnt = 0;
            pstIapOpt->u16Timercnt = 0;
            pstIapOpt->u8IapSta = IAP_FAULT;
        }

        if(pstIapOpt->u8EraseFlag)
        {
            pstIapOpt->u8EraseFlag = 0;
            if(flashInit() == 0)
            {
                if(flashEraseSector() == 0)
                {
                    pstIapOpt->u8errcnt = 0;
                    pstIapOpt->u8IapSta = IAP_FLASH;
                    crc16_reset();
                    pstIapOpt->flashaddr = ADDR_APP;
                    pstIapOpt->u32FWSize = 0;
                    sEraseRespond(pstIapOpt,ERASE_OK);
                }
                else
                {
                    pstIapOpt->u16Timercnt = 0;
                    pstIapOpt->u8errcnt++;
                    sEraseRespond(pstIapOpt,ERASE_ERR);
                }

            }
            else
            {
                pstIapOpt->u16Timercnt = 0;
                pstIapOpt->u8errcnt++;
                sEraseRespond(pstIapOpt,ERASE_ERR);
            }

        }


    }break;

    case IAP_FLASH:
    {
        if(event & ((uint16_t)1 << cIapTaskTimerEvt))
        {
            pstIapOpt->u16Timercnt++;
        }

        if(pstIapOpt->u16Timercnt >= c5sTimer || pstIapOpt->u8errcnt > 2)
        {
            pstIapOpt->u32FWSize = 0;
            pstIapOpt->u8errcnt = 0;
            pstIapOpt->u16Timercnt = 0;
            pstIapOpt->u8IapSta = IAP_FAULT;
        }

        if((pstIapOpt->u8Finish == 1) && (pstIapOpt->u32FWSize != 0))
        {
            pstIapOpt->u8Finish = 0;
            if((pstIapOpt->u32FWSize == u32BinSize) && (u32BinCrc16 == crc16_finalize()))
            {
                pstIapOpt->u16Timercnt = 0;
                pstIapOpt->u8errcnt = 0;
                AppSta.Para.u32AppCrc = u32BinCrc16;
                AppSta.Para.u32AppSize = pstIapOpt->u32FWSize;
                pstIapOpt->u32FWSize = 0;
                pstIapOpt->flashaddr = 0;
                pstIapOpt->u8boot = 0;
                pstIapOpt->u8index = 0;
                pstIapOpt->u8IapSta = IAP_WAIT;
                flashProgram(Btwo_Sector15_start,AppSta.buff,sizeof(AppSta.buff));
                sFlashDoneRespond(pstIapOpt,0);
                pstIapOpt->u8IapWay = 0;

            }
            else
            {
                pstIapOpt->u16Timercnt = 0;
                sFlashDoneRespond(pstIapOpt,1);
                pstIapOpt->u8IapSta = IAP_FAULT;
                pstIapOpt->u8IapWay = 0;
                pstIapOpt->u32FWSize = 0;
            }

        }

        if(pstIapOpt->u16FlashSize != 0)
        {
            pstIapOpt->u16Timercnt = 0;
            flash_sta = flashProgram(pstIapOpt->flashaddr,pstIapOpt->pBinDataBuff,pstIapOpt->u16FlashSize);

            if(flash_sta == 0)
            {
                crc16_update_u16Array(u16iapbuff,pstIapOpt->u16FlashSize);
                pstIapOpt->flashaddr+= pstIapOpt->u16FlashSize;
                pstIapOpt->u32FWSize += (pstIapOpt->u16FlashSize<<1);
                pstIapOpt->u8errcnt = 0;
                sFlashRespond(pstIapOpt,cFlashOK);
                if(pstIapOpt->u8index == 0xFF)
                {
                    pstIapOpt->u8index = 0;
                }
                else
                {
                    pstIapOpt->u8index++;
                }

            }
            else
            {
                pstIapOpt->u8errcnt++;
                sFlashRespond(pstIapOpt,cFlashErr);
            }
            pstIapOpt->u16FlashSize = 0;

        }

    }break;

    case IAP_FAULT:
    {


    }break;

    case IAP_LOADAPP:
    {
        uint32_t entryAddress = (uint32_t) ADDR_APP;

        DINT;
        DRTM;

        SciaRegs.SCIFFTX.bit.SCIRST = 0;
        SciaRegs.SCIFFTX.bit.SCIRST = 1;
        SciaRegs.SCIFFTX.bit.SCIFFENA = 0;
        SciaRegs.SCICTL1.bit.RXENA = 0;
        SciaRegs.SCICTL1.bit.TXENA = 0;

        ScibRegs.SCIFFTX.bit.SCIRST = 0;
        ScibRegs.SCIFFTX.bit.SCIRST = 1;
        ScibRegs.SCIFFTX.bit.SCIFFENA = 0;
        ScibRegs.SCICTL1.bit.RXENA = 0;
        ScibRegs.SCICTL1.bit.TXENA = 0;

        ((void (*)(void)) entryAddress)();

    }break;

    default:
    {}break;


    }
    }


}
