/*
 * CanTask.h
 *
 *  Created on: 2025年4月10日
 *      Author: Dell
 */

#ifndef APP_CANTASK_H_
#define APP_CANTASK_H_

#include "F28x_Project.h"
#include "hw_types.h"
#include "Can_User.h"


void sCanTask(void);
int16_t sParaCanWrite(uint16_t u16_CanBase,uint8_t *pdata,uint32_t txmsgID);

#endif /* APP_CANTASK_H_ */
