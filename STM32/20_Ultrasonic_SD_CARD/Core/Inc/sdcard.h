/*
 * sdcard.h
 *
 *  Created on: 09-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_SDCARD_H_
#define INC_SDCARD_H_

#include "fatfs.h"

uint8_t SD_Init(void);
uint8_t SD_Write(char *filename, char *data);
uint8_t SD_Read(char *filename, char *buffer);

#endif /* INC_SDCARD_H_ */
