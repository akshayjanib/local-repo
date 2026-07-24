/*
 * global.h
 *
 *  Created on: 26-Jun-2026
 *      Author: Charan M
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

#define RX_BUFFER_SIZE 100

extern uint8_t rx_buffer[RX_BUFFER_SIZE];
extern uint8_t rx_data[RX_BUFFER_SIZE];
extern uint16_t rx_index;


#endif /* INC_GLOBAL_H_ */
