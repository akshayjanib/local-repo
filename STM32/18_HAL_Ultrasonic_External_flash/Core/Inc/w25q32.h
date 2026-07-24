/*
 * w25q32.h
 *
 *  Created on: 08-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_W25Q32_H_
#define INC_W25Q32_H_

#include "main.h"

extern SPI_HandleTypeDef hspi2;

#define FLASH_CS_PORT GPIOB
#define FLASH_CS_PIN GPIO_PIN_12

#define CMD_WRITE_ENABLE      0x06
#define CMD_READ_STATUS1      0x05
#define CMD_PAGE_PROGRAM      0x02
#define CMD_READ_DATA         0x03
#define CMD_SECTOR_ERASE      0x20
#define CMD_JEDEC_ID          0x9F

void W25_Select(void);
void W25_Unselect(void);

void W25_WriteEnable(void);
uint8_t W25_ReadStatus(void);
void W25_WaitBusy(void);

void W25_ReadID(uint8_t *id);

void W25_Read(uint32_t address,uint8_t *buffer,uint16_t length);

void W25_WritePage(uint32_t address,uint8_t *buffer,uint16_t length);

void W25_EraseSector(uint32_t address);

#endif /* INC_W25Q32_H_ */
