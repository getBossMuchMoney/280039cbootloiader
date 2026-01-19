/*******************************************************************************
 * File Name: CanTask.c
 * Description: The system status machine.
 * Designer: DELL
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "CanTask.h"
#include "App.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "string.h"
#include "Can_User.h"
#include "CanFunction.h"
#include "Common.h"
#include "Crc16.h"

CAN_FRAME stCanTxbuff = {
  .CanId.IdFrame = 0,
  .u8_CanData = {0}
};

CAN_FRAME stCanRxbuff = {
  .CanId.IdFrame = 0,
  .u8_CanData = {0}
};

CanIapOpt stCanIapOpt = {
    .u32DataSize = 0,
    .u16BuffIndex = 0,
    .u8FrameIndex = 0
};


int16_t sParaCanWrite(uint16_t u16_CanBase,uint8_t *pdata,uint32_t txmsgID)
{
    CanPara_OP *pPara = &ParaCan;
    pPara->TXmod = (CAN_MODULE)u16_CanBase;
    pPara->TXobjID = CTRL_TX_OBJ;
    pPara->ptxdata = pdata;
    pPara->txMsgID = txmsgID;
    if (CAN_SendData(pPara) != CAN_OK)
    {
        return -1;
    }
    return 0;
}

void sCanTask(void)
{
    uint16_t i = 0,event = 0;
    CAN_BUFF rxdata;

    event = suwRTOSGetEvent(cPrioCan);   // Get the current task event


    if(CanaRegs.CAN_CTL.bit.Init == 1)
    {
        sCanAInit();
    }


    if (event & ((uint16_t)1 << cCanTaskActEvt))
    {
        if(deCanRXQueue(cCanBase,CTRL,&rxdata))
        {
            stCanRxbuff.CanId.IdFrame = rxdata.msgID;
            memcpy(stCanRxbuff.u8_CanData,rxdata.buff,8);

            switch(stCanRxbuff.CanId.BIT.FuncCode)
            {
            case START_BOOT:
            {
                pstIapOpt->u8boot = 1;
                pstIapOpt->u16Timercnt = 0;
                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
                stCanTxbuff.CanId.BIT.SrcId = 0x01;
                stCanTxbuff.CanId.BIT.DesId = 0x3F;
                stCanTxbuff.CanId.BIT.FuncCode = START_BOOT;
                memset(stCanTxbuff.u8_CanData,0,8);
                sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
                PfcBoot();

            }break;

            case START_IAP:
            {
                if(pstIapOpt->u8IapSta == cIapWait)
                {
                    pstIapOpt->u8IapSta = cIapErase;
                    pstIapOpt->u16Timercnt = 0;
                    pstIapOpt->u8IapWay = cIapByCan;
                    sRTOSEventSend(cIapPara, cIapTaskActEvt);
                    for(i = 0;i < 4;i++)
                    {
                        __byte((int16_t*)&u32BinSize,i) = rxdata.buff[i];
                        __byte((int16_t*)&u32BinCrc16,i) = rxdata.buff[4+i];
                    }
                    sIapEnRespond(pstIapOpt);
                }

            }break;

            case ERASE_CMD:
            {
                if(pstIapOpt->u8IapSta == cIapErase)
                {
                    pstIapOpt->u8EraseFlag = 1;
                    pstIapOpt->u16Timercnt = 0;
                    sRTOSEventSend(cIapPara, cIapTaskActEvt);
                }

            }break;

            case FLASH_CMD:
            {
                if(stCanIapOpt.u32DataSize != 0)
                {
                    uint16_t crc = u16buff_CRC16(pstIapOpt->pBinDataBuff,stCanIapOpt.u32DataSize>>1);
                    if((stCanRxbuff.u8_CanData[0] == (crc&0xFF)) && (stCanRxbuff.u8_CanData[1] == (crc >> 8)))
                    {
                        pstIapOpt->u16FlashSize = stCanIapOpt.u32DataSize>>1;
                        stCanIapOpt.u32DataSize = 0;
                        stCanIapOpt.u8FrameIndex = 0;
                        stCanIapOpt.u16BuffIndex = 0;
                        sRTOSEventSend(cIapPara, cIapTaskActEvt);

                    }
                    else
                    {
                        stCanIapOpt.u32DataSize = 0;
                        stCanIapOpt.u8FrameIndex = 0;
                        stCanIapOpt.u16BuffIndex = 0;
                        sFlashRespond(pstIapOpt,CANIAP_CHECK_ERR);
                    }
                }
                else
                {
                    sFlashRespond(pstIapOpt,CANIAP_CHECK_ERR);
                }

            }break;

            case END_IAP:
            {
                if(pstIapOpt->u8IapSta == cIapFlash )
                {
                   pstIapOpt->u8Finish = 1;
                   sRTOSEventSend(cIapPara, cIapTaskActEvt);
                }
            }break;

            default:
            {}break;

            }
        }
    }

    if (event & ((uint16_t)1 << cCanTaskForwEvt))
    {
        if(deCanRXQueue(cCanBase,CTRL,&rxdata))
        {
            stCanRxbuff.CanId.IdFrame = rxdata.msgID;
            memcpy(stCanRxbuff.u8_CanData,rxdata.buff,8);

            switch(stCanRxbuff.CanId.BIT.FuncCode)
            {

            case START_IAP:
            {
                for(i = 0;i < 4;i++)
                {
                   __byte((int16_t*)&u32BinSize,i) = rxdata.buff[i];
                   __byte((int16_t*)&u32BinCrc16,i) = rxdata.buff[4+i];
                }
                PfcIap();

            }break;

            case ERASE_CMD:
            {
                PfcErase();

            }break;

            case FLASH_CMD:
            {
                if(stCanIapOpt.u32DataSize != 0)
                {
                    PfcFlash();
                    stCanIapOpt.u32DataSize = 0;
                }

            }break;

            case END_IAP:
            {
                PfcFlashDone();
            }break;

            default:
            {}break;

            }
        }

    }

    if(event & ((uint16_t)1 << cCanTaskRcvErrEvt))
    {
        stCanTxbuff.CanId.BIT.Index = stCanIapOpt.u8FrameIndex;
        stCanTxbuff.CanId.BIT.AckSts = CANIAP_INDEX_ERR;
        stCanTxbuff.CanId.BIT.SrcId = stCanRxbuff.CanId.BIT.DesId;
        stCanTxbuff.CanId.BIT.DesId = 0x3F;
        stCanTxbuff.CanId.BIT.FuncCode = RCV_DATA;
        memset(stCanTxbuff.u8_CanData,0,8);
        sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
        stCanIapOpt.u8FrameIndex = 0;
        stCanIapOpt.u16BuffIndex = 0;
        stCanIapOpt.u32DataSize = 0;
    }

}
