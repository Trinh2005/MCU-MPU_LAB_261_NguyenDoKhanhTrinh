/*
 * global.h
 *
 *  Created on: Nov 30, 2025
 *      Author: tntam
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

#define MAX_BUFFER_SIZE		30

//value of command_flag (output of parser fsm)
#define NORMAL				0
#define RST_DETECTED		1
#define OK_DETECTED			2

//state of parser fsm
#define PARSER_IDLE			20	// cho ky tu '!'
#define PARSER_RECEIVING	21	// dang nhan noi dung lenh, cho ky tu '#'

#define MAX_COMMAND_SIZE	10

//state  of communication fsm
#define UART_IDLE		10
#define UART_SEND		11
#define UART_WAIT		12

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

extern int command_flag; // 0: empty, 1: RST, 2: OK
extern char command_data[MAX_COMMAND_SIZE];  // noi dung lenh vua nhan: "RST" hoac "OK"

extern int status_uart;  // current state of uart fsm

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;



#endif /* INC_GLOBAL_H_ */
