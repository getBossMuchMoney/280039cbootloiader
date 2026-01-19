/*
 * flashread.c
 *
 *  Created on: 2025骞�3鏈�27鏃�
 *      Author: Dell
 */

#include <stdint.h>
#include "F021_F28003x_C28x.h"
#include "flashinit.h"
#include "flashread.h"
#include "flash_programming_f28003x.h"
#include "F28x_Project.h"


#pragma CODE_SECTION(flashRead, ".TI.ramfunc");
int8_t flashRead(uint32_t address,uint32_t *pdata,uint32_t length)
{
    uint32_t i = 0;
    uint16_t *pu16value = NULL;
    pu16value = (uint16_t *)address;
    for(i = 0;i < length;i++)
    {
        pdata[i] = (((uint32_t)pu16value[i*2 + 1])<<16) | ((uint32_t)pu16value[i*2]);
    }
    return 0;

}
