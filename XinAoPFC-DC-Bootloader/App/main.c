/*******************************************************************************
 * File Name: main.c
 * Description: The main function for the system. The MCU initialization and Task
 *              creation will be finished in the function as well as the execution
 *              of the background loop.
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "F28x_Project.h"
#include "App.h"
#include "Gpio_User.h"
#include "flash_programming_f28003x.h" // Flash API example header file
#include "F021_F28003x_C28x.h"
#include "Gpio_User.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "IapTask.h"
#include "UartTask.h"
#include "UartFunction.h"
#include "Common.h"
#include "Crc16.h"
#include "CanTask.h"


void main(void)
{
    sMcuInitial();

    SciQueueInit(SCIA,0);
    SciQueueInit(SCIB,0);
    //The RTOS initialization
    sRTOSInit();


    sRTOSTaskCreate(sIapTask,cIapPara,c250ms,0);
    sRTOSTaskCreate(sCanTask,cPrioCan,c20ms,0);
    sRTOSTaskCreate(sSciTask,cPrioUart,c100ms,0);


    sRTOSTaskStart();

    for(;;)
    {
        //Task schedule
        (*Task_Struct_Table[sRTOSFindHighPrioRdyTask()].pTaskFuncAddr)();
    }

}


