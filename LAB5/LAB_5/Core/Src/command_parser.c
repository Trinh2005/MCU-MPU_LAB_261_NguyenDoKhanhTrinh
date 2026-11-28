/*
 * command_parser.c
 *
 *  Created on: Nov 30, 2025
 *      Author: tntam
 */


#include "command_parser.h"
#include <string.h>

/*
 * May trang thai tach lenh, xu ly tung ky tu trong buffer:
 *
 *   PARSER_IDLE      --'!'-->  PARSER_RECEIVING  (bat dau lenh moi)
 *   PARSER_RECEIVING --'!'-->  PARSER_RECEIVING  (bo lenh dang do, bat dau lai)
 *   PARSER_RECEIVING --'#'-->  PARSER_IDLE       (ket thuc lenh: so sanh "RST" / "OK")
 *   PARSER_RECEIVING --ky tu khac--> luu vao command_data (qua dai thi bo lenh, ve IDLE)
 *
 * Dau ra: command_flag (RST_DETECTED / OK_DETECTED) va command_data.
 */

static int parser_state = PARSER_IDLE;
static uint8_t read_index = 0;              // vi tri ky tu tiep theo can doc trong buffer
static char received[MAX_COMMAND_SIZE];     // noi dung giua '!' va '#'
static int received_length = 0;

void command_parser_fsm(){
	// Doc het cac ky tu moi ma ngat UART da them vao buffer
	while(read_index != index_buffer){
		char c = buffer[read_index++];
		if(read_index == MAX_BUFFER_SIZE) read_index = 0;

		switch(parser_state){
			case PARSER_IDLE:
				if(c == '!'){
					received_length = 0;
					parser_state = PARSER_RECEIVING;
				}
				break;

			case PARSER_RECEIVING:
				if(c == '!'){
					received_length = 0;                // bat dau lai lenh moi
				}
				else if(c == '#'){
					received[received_length] = '\0';
					if(strcmp(received, "RST") == 0){
						strcpy(command_data, received);
						command_flag = RST_DETECTED;
					}
					else if(strcmp(received, "OK") == 0){
						strcpy(command_data, received);
						command_flag = OK_DETECTED;
					}
					parser_state = PARSER_IDLE;
				}
				else if(received_length < MAX_COMMAND_SIZE - 1){
					received[received_length++] = c;
				}
				else{
					parser_state = PARSER_IDLE;         // lenh qua dai -> bo
				}
				break;

			default:
				parser_state = PARSER_IDLE;
				break;
		}
	}
}
