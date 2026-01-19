
#define FLASH_INIT_GLOBALS 1

#include "F021_F28003x_C28x.h"
#include "flashinit.h"
#include "F28x_Project.h"

#pragma CODE_SECTION(flashInit, ".TI.ramfunc");
int flashInit()
{
    Fapi_StatusType  oReturnCheck;
    //
    // Initialize the Flash API by providing the Flash register base address
    // and operating frequency(in MHz).
    // This function is required to initialize the Flash API based on System
    // frequency before any other Flash API operation can be performed.
    // This function must also be called whenever System frequency or RWAIT is
    // changed.
    //
    EALLOW;
    oReturnCheck = Fapi_initializeAPI(F021_CPU0_BASE_ADDRESS,120);

    if(oReturnCheck != Fapi_Status_Success)
    {
        return -1;
    }

    //
    // Initialize the Flash banks and FMC for erase and program operations.
    // Fapi_setActiveFlashBank() function sets the Flash banks and FMC for
    // further Flash operations to be performed on the banks.
    //
    Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 0;
    oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank0);
    if(oReturnCheck != Fapi_Status_Success)
    {
        return -2;
    }
    //Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 1;


    //Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 0;
    oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank1);
    if(oReturnCheck != Fapi_Status_Success)
    {
        return -3;
    }
    //Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 1;

    //Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 0;
    oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank2);
    if(oReturnCheck != Fapi_Status_Success)
    {
        return -4;
    }

    Flash0CtrlRegs.FRD_INTF_CTRL.bit.PREFETCH_EN = 1;

    EDIS;
    return 0;
}
