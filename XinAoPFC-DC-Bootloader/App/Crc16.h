/*
 * Crc16.h
 *
 *  Created on: 2025骞�4鏈�17鏃�
 *      Author: Dell
 */

#ifndef APP_CRC16_H_
#define APP_CRC16_H_
#include "F28x_Project.h"
#include "Common.h"
uint16_t u16buff_CRC16(uint16_t *pdata, uint16_t length);
unsigned int CRC16(unsigned int * puchMsg,unsigned int usDataLen);
void crc16_update_u16Array(const uint16_t* pdata, uint32_t length);
uint16_t crc16_finalize(void);
void crc16_reset(void);
void U8Array_TO_U16Array(uint8_t *pU8buff,uint16_t *pU16buff,uint16_t U8buffSize);

#endif /* APP_CRC16_H_ */
