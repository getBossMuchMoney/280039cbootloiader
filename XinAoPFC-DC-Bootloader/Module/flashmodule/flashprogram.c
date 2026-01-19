#define FLASH_PROGRAM_GLOBALS

#include "F28x_Project.h"
#include "F021_F28003x_C28x.h"
#include "flashinit.h"
#include "flashprogram.h"
#include "flash_programming_f28003x.h"

#pragma CODE_SECTION(flashProgram, ".TI.ramfunc");
int flashProgram(uint32_t flashaddr, uint16_t *buf, uint32_t len)
{
    uint32 u32Index = 0;
    uint16 i = 0;
    Fapi_StatusType  oReturnCheck;
    Fapi_FlashStatusType  oFlashStatus;
    Fapi_FlashStatusWordType  oFlashStatusWord;

    if(len % 8)    //Ҫ��128λ����
        return -1;

    if(!buf)
        return -2;

    EALLOW;
    //Flash0EccRegs.ECC_ENABLE.bit.ENABLE = 0x0;
    for(i=0, u32Index = flashaddr;
       (u32Index < (flashaddr + len));
       i += 8, u32Index += 8)
    {

        oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)u32Index,buf+i,
                                               8, 0, 0, Fapi_AutoEccGeneration);
        //
        // Wait until the Flash program operation is over
        //
        while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);

        if(oReturnCheck != Fapi_Status_Success)
        {
            //
            // Check Flash API documentation for possible errors
            //
            return -3;
        }

        //
        // Read FMSTAT register contents to know the status of FSM after
        // program command to see if there are any program operation related
        // errors
        //
        oFlashStatus = Fapi_getFsmStatus();

        if(oFlashStatus != 0)
        {
            return -4;
        }

        //
        // Verify the programmed values.  Check for any ECC errors.
        //
        oReturnCheck = Fapi_doVerify((uint32 *)u32Index,
                                     4, (uint32 *)(uint32)(buf + i),
                                     &oFlashStatusWord);

        if(oReturnCheck != Fapi_Status_Success)
        {
            //
            // Check Flash API documentation for possible errors
            //
            return -5;
        }
    }
    //Flash0EccRegs.ECC_ENABLE.bit.ENABLE = 0xA;
    EDIS;

    return 0;
}
