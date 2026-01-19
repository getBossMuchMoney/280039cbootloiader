#define FLASH_ERASE_GLOBALS

#include <stdint.h>
#include "F021_F28003x_C28x.h"
#include "flashinit.h"
#include "flasherase.h"
#include "flash_programming_f28003x.h"
#include "F28x_Project.h"

//ǰ32������Ϊboot�ռ䣬��ֹ����
#pragma CODE_SECTION(flashEraseSector, ".TI.ramfunc");
int flashEraseSector(void)
{
    Fapi_StatusType  oReturnCheck;
    Fapi_FlashStatusType  oFlashStatus;
    Fapi_FlashStatusWordType  oFlashStatusWord;

    EALLOW;
    oReturnCheck = Fapi_issueBankEraseCommand((uint32 *)Bzero_Sector4_start, 0x000F);

    // Wait until FSM is done with bank erase operation
    while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady)
    {

    }

    if(oReturnCheck != Fapi_Status_Success)
    {
        return -1;
    }

    // Read FMSTAT register contents to know the status of FSM after
    // erase command to see if there are any erase operation related errors
    oFlashStatus = Fapi_getFsmStatus();
    if(oFlashStatus != 0)
    {
        return -2;
    }


    oReturnCheck = Fapi_issueBankEraseCommand((uint32 *)FlashBank1StartAddress, 0);

    // Wait until FSM is done with bank erase operation
    while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady)
    {

    }

    if(oReturnCheck != Fapi_Status_Success)
    {
        return -1;
    }

    // Read FMSTAT register contents to know the status of FSM after
    // erase command to see if there are any erase operation related errors
    oFlashStatus = Fapi_getFsmStatus();
    if(oFlashStatus != 0)
    {
        return -2;
    }

    oReturnCheck = Fapi_issueBankEraseCommand((uint32 *)FlashBank2StartAddress, 0);

    // Wait until FSM is done with bank erase operation
    while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady)
    {

    }

    if(oReturnCheck != Fapi_Status_Success)
    {
        return -1;
    }

    // Read FMSTAT register contents to know the status of FSM after
    // erase command to see if there are any erase operation related errors
    oFlashStatus = Fapi_getFsmStatus();
    if(oFlashStatus != 0)
    {
        return -2;
    }

    oReturnCheck = Fapi_doBlankCheck((uint32_t*)Bzero_Sector4_start,(44*Sector8KB_u32length),&oFlashStatusWord);

    if(oReturnCheck != Fapi_Status_Success)
    {
        // Check Flash API documentation for error info
        return -3;
    }
    EDIS;

    return 0;
}
