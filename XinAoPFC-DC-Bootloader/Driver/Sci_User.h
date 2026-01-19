/*
 * Sci_User.h
 *
 *  Created on: 2024��12��17��
 *      Author: dell
 */

#ifndef DRIVER_SCI_USER_H_
#define DRIVER_SCI_USER_H_

#include "App.h"
#include "F28x_Project.h"

typedef enum
{
    BAND9600 = 0,
    BAND19200,
    BAND38400,
    BAND57600,
    BAND115200
}BAND_CONFIG;

void sSciInit(void);
extern uint16_t u16SciBandConfigList[5][2];


#endif /* DRIVER_SCI_USER_H_ */
