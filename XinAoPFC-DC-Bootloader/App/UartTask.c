/*******************************************************************************
 * File Name: UartTask.c
 * Description: The system status machine.
 * Designer: DELL
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "UartTask.h"
#include "App.h"
#include "Common.h"
#include "Crc16.h"
#include "F28x_Project.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "Sci_User.h"
#include "UartFunction.h"
#include "string.h"
#include "Can_User.h"

uint8_t sci_buff[SCI_BUFF_SIZE] = {0};
uint16_t scibtxbuff[10] = {0};
uint8_t sciatxbuff[2100] = {0};


void PfcBoot(void)
{
    sciatxbuff[0] = 's';
    sciatxbuff[1] = 't';
    sciatxbuff[2] = 'o';
    sciatxbuff[3] = 'p';
    sUartWrite(SCIA, sciatxbuff, 4);
}

void PfcIap(void)
{
    uint16_t crc16 = 0;
    sciatxbuff[0] = 'i';
    sciatxbuff[1] = 'a';
    sciatxbuff[2] = 'p';
    sciatxbuff[3] = 1;
    sciatxbuff[4] = u32BinSize&0xFF;
    sciatxbuff[5] = (u32BinSize>>8)&0xFF;
    sciatxbuff[6] = (u32BinSize>>16)&0xFF;
    sciatxbuff[7] = (u32BinSize>>24)&0xFF;
    sciatxbuff[8] = u32BinCrc16&0xFF;
    sciatxbuff[9] = (u32BinCrc16>>8)&0xFF;
    sciatxbuff[10] = (u32BinCrc16>>16)&0xFF;
    sciatxbuff[11] = (u32BinCrc16>>24)&0xFF;
    crc16 = CRC16(sciatxbuff, 12);
    sciatxbuff[12] = crc16&0xFF;
    sciatxbuff[13] = crc16>>8;
    sUartWrite(SCIA, sciatxbuff, 14);
}

void PfcErase(void)
{
    uint16_t crc16 = 0;
    sciatxbuff[0] = 'e';
    sciatxbuff[1] = 'r';
    sciatxbuff[2] = 'a';
    sciatxbuff[3] = 's';
    sciatxbuff[4] = 'e';
    sciatxbuff[5] = 1;
    crc16 = CRC16(sciatxbuff, 6);
    sciatxbuff[6] = crc16&0xFF;
    sciatxbuff[7] = crc16>>8;
    sUartWrite(SCIA, sciatxbuff, 8);

}

void PfcFlash(void)
{
    uint16_t crc16 = 0;
    sciatxbuff[0] = 0x55;
    sciatxbuff[1] = 0xaa;
    sciatxbuff[2] = 1;
    sciatxbuff[3] = stCanIapOpt.u32DataSize>>8;
    sciatxbuff[4] = stCanIapOpt.u32DataSize&0xFF;
    sciatxbuff[5] = pstIapOpt->u8index;
    if(pstIapOpt->u8index == 0xFF)
    {
        pstIapOpt->u8index = 0;
    }
    else
    {
        pstIapOpt->u8index++;
    }
    crc16 = CRC16(sciatxbuff, 6 + stCanIapOpt.u32DataSize);
    sciatxbuff[6 + stCanIapOpt.u32DataSize] = crc16&0xFF;
    sciatxbuff[7 + stCanIapOpt.u32DataSize] = crc16>>8;
    sUartWrite(SCIA, sciatxbuff, 8 + stCanIapOpt.u32DataSize);
}

void PfcFlashDone(void)
{
    uint16_t crc16 = 0;
    sciatxbuff[0] = 'd';
    sciatxbuff[1] = 'o';
    sciatxbuff[2] = 'n';
    sciatxbuff[3] = 'e';
    sciatxbuff[4] = 1;
    crc16 = CRC16(sciatxbuff, 5);
    sciatxbuff[5] = crc16&0xFF;
    sciatxbuff[6] = crc16>>8;
    sUartWrite(SCIA, sciatxbuff, 7);
}

void PfcSetBandRate(BAND_CONFIG cmd)
{
    uint16_t crc16 = 0;
    sciatxbuff[0] = 0x55;
    sciatxbuff[1] = 0x55;
    sciatxbuff[2] = cmd;
    crc16 = CRC16(sciatxbuff, 3);
    sciatxbuff[3] = crc16&0xFF;
    sciatxbuff[4] = crc16>>8;
    sUartWrite(SCIA, sciatxbuff, 5);

}

uint16_t sci_size = 0;
void sSciTask(void)
{
    uint16_t i = 0, event = 0, crc16 = 0;

    event = suwRTOSGetEvent(cPrioUart); // Get the current task event

    if (event & ((uint16_t)1 << cUartTaskSciaEvt))
    {
        get_scidata(SCIA, sci_buff, &sci_size);

        if (sci_size < 4)
        {
            memset(sci_buff, 0, sci_size);
            return;
        }
        else
        {
            pstIapOpt->sci = SCIA;
            if (sci_buff[0] == 's' && sci_buff[1] == 't' &&
                sci_buff[2] == 'o' && sci_buff[3] == 'p')
            {
                pstIapOpt->u8boot = 1;
                pstIapOpt->u16Timercnt = 0;
            }
            else
            {
                crc16 = CRC16(sci_buff, sci_size - 2);
                if (((crc16 & 0x00FF) == sci_buff[sci_size - 2]) &&
                    ((crc16 >> 8) == sci_buff[sci_size - 1]))
                {

                    if (sci_buff[0] == 'i' && sci_buff[1] == 'a' &&
                             sci_buff[2] == 'p')
                    {
                        if (sci_size == 6)
                        {
                            PfcSetBandRate(BAND115200);
                            DELAY_US(100000);
                            SciaRegs.SCIHBAUD.bit.BAUD = u16SciBandConfigList[BAND115200][0];
                            SciaRegs.SCILBAUD.bit.BAUD = u16SciBandConfigList[BAND115200][1];
                            stCanTxbuff.CanId.BIT.SrcId = 0x41;
                            stCanTxbuff.CanId.BIT.DesId = 0x3F;
                            stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
                            stCanTxbuff.CanId.BIT.FuncCode = START_IAP;
                            memset(stCanTxbuff.u8_CanData,0,8);
                            sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
                        }
                        else
                        {
                            if (sci_buff[3] == device_id && sci_size == 14)
                            {
                                if (pstIapOpt->u8IapSta == cIapWait)
                                {
                                    pstIapOpt->u8IapSta = cIapErase;
                                    pstIapOpt->u16Timercnt = 0;
                                    pstIapOpt->u8IapWay = cIapByUart;
                                    sRTOSEventSend(cIapPara, cIapTaskActEvt);
                                    for (i = 0; i < 4; i++)
                                    {
                                        __byte((int16_t *)&u32BinSize, i) = sci_buff[4 + i];
                                        __byte((int16_t *)&u32BinCrc16, i) = sci_buff[8 + i];
                                    }
                                    sIapEnRespond(pstIapOpt);
                                }
                            }

                        }
                    }
                    else if (sci_buff[0] == 'e' && sci_buff[1] == 'r' &&
                             sci_buff[2] == 'a' && sci_buff[3] == 's' &&
                             sci_buff[4] == 'e')
                    {
                        if (sci_size == 9)
                        {
                            if(sci_buff[6] == 0)
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
                            }
                            else
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_ERR;
                            }
                            stCanTxbuff.CanId.BIT.SrcId = 0x41;
                            stCanTxbuff.CanId.BIT.DesId = 0x3F;
                            stCanTxbuff.CanId.BIT.FuncCode = ERASE_CMD;
                            memset(stCanTxbuff.u8_CanData,0,8);
                            sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
                        }
                        else
                        {
                            if (sci_buff[5] == device_id && sci_size == 8)
                            {
                                if (pstIapOpt->u8IapSta == cIapErase)
                                {
                                    pstIapOpt->u8EraseFlag = 1;
                                    pstIapOpt->u16Timercnt = 0;
                                    sRTOSEventSend(cIapPara, cIapTaskActEvt);
                                }
                            }

                        }
                    }
                    else if (sci_buff[0] == 'd' && sci_buff[1] == 'o' &&
                             sci_buff[2] == 'n' && sci_buff[3] == 'e')
                    {
                        if (sci_size == 8)
                        {
                            if(sci_buff[5] == 0)
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
                            }
                            else
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_ERR;
                            }
                            stCanTxbuff.CanId.BIT.SrcId = 0x41;
                            stCanTxbuff.CanId.BIT.DesId = 0x3F;
                            stCanTxbuff.CanId.BIT.FuncCode = END_IAP;
                            memset(stCanTxbuff.u8_CanData,0,8);
                            sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
                        }
                        else
                        {
                            if (sci_buff[4] == device_id)
                            {
                                if (pstIapOpt->u8IapSta == cIapFlash)
                                {
                                    pstIapOpt->u8Finish = 1;
                                    sRTOSEventSend(cIapPara, cIapTaskActEvt);
                                }
                            }
                        }
                    }
                    else if (sci_buff[0] == 0x55 && sci_buff[1] == 0xaa)
                    {
                        if (sci_size == 7)
                        {
                            if(sci_buff[4] == 0)
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_OK;
                            }
                            else
                            {
                                stCanTxbuff.CanId.BIT.AckSts = CANIAP_CHECK_ERR;
                            }
                            stCanTxbuff.CanId.BIT.SrcId = 0x41;
                            stCanTxbuff.CanId.BIT.DesId = 0x3F;
                            stCanTxbuff.CanId.BIT.FuncCode = FLASH_CMD;
                            memset(stCanTxbuff.u8_CanData,0,8);
                            sParaCanWrite(cCanBase,stCanTxbuff.u8_CanData,stCanTxbuff.CanId.IdFrame);
                        }
                        else
                        {
                            if (pstIapOpt->u8IapSta == cIapFlash)
                            {
                                if (sci_buff[5] == pstIapOpt->u8index)
                                {
                                    uint16_t size = (sci_buff[3] << 8) | sci_buff[4];
                                    if (size == sci_size - 8)
                                    {
                                        pstIapOpt->u16FlashSize = size >> 1;
                                        U8Array_TO_U16Array(sci_buff + 6,pstIapOpt->pBinDataBuff, size);
                                        sRTOSEventSend(cIapPara,cIapTaskActEvt);
                                    }
                                    else
                                    {
                                        sFlashRespond(pstIapOpt, cLengthErr);
                                    }
                                }
                                else
                                {
                                    sFlashRespond(pstIapOpt, cIndexErr);
                                }
                            }
                        }
                    }
                    else if (sci_buff[0] == 0x55 && sci_buff[1] == 0x55)
                    {
                        if (sci_buff[2] < 5)
                        {
                            SciaRegs.SCIHBAUD.bit.BAUD = u16SciBandConfigList[sci_buff[2]][0];
                            SciaRegs.SCILBAUD.bit.BAUD = u16SciBandConfigList[sci_buff[2]][1];
                        }
                    }
                }
            }
        }


    }

    if (event & ((uint16_t)1 << cUartTaskScibEvt))
    {
        get_scidata(SCIB, sci_buff, &sci_size);

        if (sci_size < 4)
        {
            memset(sci_buff, 0, sci_size);
            return;
        }
        else
        {
            pstIapOpt->sci = SCIB;
            if (sci_buff[0] == 's' && sci_buff[1] == 't' &&
                sci_buff[2] == 'o' && sci_buff[3] == 'p')
            {
                pstIapOpt->u8boot = 1;
                pstIapOpt->u16Timercnt = 0;
            }
            else
            {
                crc16 = CRC16(sci_buff, sci_size - 2);
                if (((crc16 & 0x00FF) == sci_buff[sci_size - 2]) &&
                    ((crc16 >> 8) == sci_buff[sci_size - 1]))
                {
                    if (sci_buff[0] == 0x55 && sci_buff[1] == 0x55)
                    {
                        if (sci_buff[2] < 5)
                        {
                            ScibRegs.SCIHBAUD.bit.BAUD = u16SciBandConfigList[sci_buff[2]][0];
                            ScibRegs.SCILBAUD.bit.BAUD = u16SciBandConfigList[sci_buff[2]][1];
                        }
                    }
                    else if (sci_buff[0] == 0xAA && sci_buff[1] == 0xAA &&
                             sci_buff[2] == device_id)
                    {
                        scibtxbuff[0] = 0xAA;
                        scibtxbuff[1] = 0xAA;
                        scibtxbuff[2] = device_id;
                        crc16 = CRC16(scibtxbuff, 3);
                        scibtxbuff[3] = crc16 & 0xFF;
                        scibtxbuff[4] = crc16 >> 8;
                        sUartWrite(SCIB, scibtxbuff, 5);
                    }
                    else if (sci_buff[0] == 'i' && sci_buff[1] == 'a' &&
                             sci_buff[2] == 'p')
                    {
                        if (sci_buff[3] == device_id && sci_size == 14)
                        {
                            if (pstIapOpt->u8IapSta == cIapWait)
                            {
                                pstIapOpt->u8IapSta = cIapErase;
                                pstIapOpt->u16Timercnt = 0;
                                pstIapOpt->u8IapWay = cIapByUart;
                                sRTOSEventSend(cIapPara, cIapTaskActEvt);
                                for (i = 0; i < 4; i++)
                                {
                                    __byte((int16_t *)&u32BinSize, i) = sci_buff[4 + i];
                                    __byte((int16_t *)&u32BinCrc16, i) = sci_buff[8 + i];
                                }
                                sIapEnRespond(pstIapOpt);
                            }
                        }
                    }
                    else if (sci_buff[0] == 'e' && sci_buff[1] == 'r' &&
                             sci_buff[2] == 'a' && sci_buff[3] == 's' &&
                             sci_buff[4] == 'e')
                    {
                        if (sci_buff[5] == device_id && sci_size == 8)
                        {
                            if (pstIapOpt->u8IapSta == cIapErase)
                            {
                                pstIapOpt->u8EraseFlag = 1;
                                pstIapOpt->u16Timercnt = 0;
                                sRTOSEventSend(cIapPara, cIapTaskActEvt);
                            }
                        }
                    }
                    else if (sci_buff[0] == 'd' && sci_buff[1] == 'o' &&
                             sci_buff[2] == 'n' && sci_buff[3] == 'e')
                    {
                        if (sci_buff[4] == device_id)
                        {
                            if (pstIapOpt->u8IapSta == cIapFlash)
                            {
                                pstIapOpt->u8Finish = 1;
                                sRTOSEventSend(cIapPara, cIapTaskActEvt);
                            }
                        }
                    }
                    else if (sci_buff[0] == 0x55 && sci_buff[1] == 0xaa &&
                             sci_buff[2] == device_id)
                    {
                        if (pstIapOpt->u8IapSta == cIapFlash)
                        {
                            if (sci_buff[5] == pstIapOpt->u8index)
                            {
                                uint16_t size = (sci_buff[3] << 8) | sci_buff[4];
                                if (size == sci_size - 8)
                                {
                                    pstIapOpt->u16FlashSize = size >> 1;
                                    U8Array_TO_U16Array(sci_buff + 6,pstIapOpt->pBinDataBuff, size);
                                    sRTOSEventSend(cIapPara,cIapTaskActEvt);
                                }
                                else
                                {
                                    sFlashRespond(pstIapOpt, cLengthErr);
                                }
                            }
                            else
                            {
                                sFlashRespond(pstIapOpt, cIndexErr);
                            }
                        }
                    }
                }
            }
        }

        memset(sci_buff, 0, sci_size);
    }

    if (event & ((uint16_t)1 << cUartTaskTimerEvt))
    {

    }
}
