/*
 * w25q32.c
 *
 *  Created on: 06-Jul-2026
 *      Author: Charan M
 */

#include "w25q32.h"

void W25_Select()
{
    HAL_GPIO_WritePin(FLASH_CS_PORT,FLASH_CS_PIN,GPIO_PIN_RESET);
}

void W25_Unselect()
{
    HAL_GPIO_WritePin(FLASH_CS_PORT,FLASH_CS_PIN,GPIO_PIN_SET);
}

void W25_WriteEnable()
{
    uint8_t cmd=CMD_WRITE_ENABLE;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,&cmd,1,100);

    W25_Unselect();
}

uint8_t W25_ReadStatus()
{
    uint8_t cmd=CMD_READ_STATUS1;
    uint8_t status;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,&cmd,1,100);

    HAL_SPI_Receive(&hspi2,&status,1,100);

    W25_Unselect();

    return status;
}

void W25_WaitBusy()
{
    while(W25_ReadStatus()&0x01);
}

void W25_ReadID(uint8_t *id)
{
    uint8_t cmd=CMD_JEDEC_ID;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,&cmd,1,100);

    HAL_SPI_Receive(&hspi2,id,3,100);

    W25_Unselect();
}

void W25_Read(uint32_t address,uint8_t *buffer,uint16_t length)
{
    uint8_t cmd[4];

    cmd[0]=CMD_READ_DATA;

    cmd[1]=(address>>16)&0xFF;
    cmd[2]=(address>>8)&0xFF;
    cmd[3]=address&0xFF;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,cmd,4,100);

    HAL_SPI_Receive(&hspi2,buffer,length,1000);

    W25_Unselect();
}

void W25_WritePage(uint32_t address,uint8_t *buffer,uint16_t length)
{
    uint8_t cmd[4];

    W25_WriteEnable();

    cmd[0]=CMD_PAGE_PROGRAM;

    cmd[1]=(address>>16)&0xFF;
    cmd[2]=(address>>8)&0xFF;
    cmd[3]=address&0xFF;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,cmd,4,100);

    HAL_SPI_Transmit(&hspi2,buffer,length,1000);

    W25_Unselect();

    W25_WaitBusy();
}

void W25_EraseSector(uint32_t address)
{
    uint8_t cmd[4];

    W25_WriteEnable();

    cmd[0]=CMD_SECTOR_ERASE;

    cmd[1]=(address>>16)&0xFF;
    cmd[2]=(address>>8)&0xFF;
    cmd[3]=address&0xFF;

    W25_Select();

    HAL_SPI_Transmit(&hspi2,cmd,4,100);

    W25_Unselect();

    W25_WaitBusy();
}
