/*
 * ringbuffer.h
 *
 *  Created on: 08-Jul-2026
 *      Author: Charan M
 */

#ifndef INC_RINGBUFFER_H_
#define INC_RINGBUFFER_H_

#include "main.h"

#define MAX_RECORDS    5

typedef struct
{
    uint32_t count;
    float distance;
}Record_t;

void RingBuffer_Init(void);

void RingBuffer_Save(float distance);

void RingBuffer_PrintAll(void);


#endif /* INC_RINGBUFFER_H_ */
