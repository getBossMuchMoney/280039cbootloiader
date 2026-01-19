/*
 * IapTask.h
 *
 *  Created on: 2025��3��17��
 *      Author: Dell
 */

#ifndef APP_IAPTASK_H_
#define APP_IAPTASK_H_

#include "App.h"
#include "F28x_Project.h"



#define ADDR_APP            0x88000
#define APP_LEN             0x39FFE

#define ERASE_OK   0
#define ERASE_ERR   1

#define c5sTimer   20
#define c10sTimer  40

typedef enum
{
    IAP_WAIT = 0,
    IAP_ERASE,
    IAP_FLASH,
    IAP_FAULT,
    IAP_LOADAPP
}IAP_STA;

typedef union
{
  struct
  {
    uint32_t u32AppCrc;
    uint32_t u32AppSize;
    uint32_t u32Resv[2];
  }Para;

  uint16_t buff[8];
}U_AppSta;

void sIapTask(void);

#endif /* APP_IAPTASK_H_ */
