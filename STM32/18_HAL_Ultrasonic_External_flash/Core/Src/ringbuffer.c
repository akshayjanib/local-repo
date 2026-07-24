/*
 * ringbuffer.c
 *
 *  Created on: 06-Jul-2026
 *      Author: Akshay Kumar
 */
#include "ringbuffer.h"
#include "w25q32.h"
#include <stdio.h>

static uint32_t writeIndex = 0;
static uint32_t sampleCount = 1;

#define FLASH_RECORD_START      0x000000

static uint32_t RecordAddress(uint32_t index)
{
    return FLASH_RECORD_START + (index * sizeof(Record_t));
}

void RingBuffer_Init(void)
{
    writeIndex = 0;
    sampleCount = 1;
}

void RingBuffer_Save(float distance)
{
    Record_t rec;

    rec.count = sampleCount++;
    rec.distance = distance;

    uint32_t address = RecordAddress(writeIndex);

    W25_EraseSector(address);

    W25_WritePage(address,
                  (uint8_t *)&rec,
                  sizeof(Record_t));

    writeIndex++;

    if(writeIndex >= MAX_RECORDS)
        writeIndex = 0;
}

void RingBuffer_PrintAll(void)
{
    Record_t rec;

    printf("\r\n---------------------------\r\n");

    for(int i=0;i<MAX_RECORDS;i++)
    {
        uint32_t address = RecordAddress(i);

        W25_Read(address,
                 (uint8_t *)&rec,
                 sizeof(Record_t));

        printf("Slot %d\r\n",i);

        printf("Count = %lu\r\n",rec.count);

        printf("Distance = %.2f cm\r\n",
               rec.distance);

        printf("---------------------------\r\n");
    }
}
