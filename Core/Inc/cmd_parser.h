/*
 * cmd_parser.h
 *
 *  Created on: Aug 11, 2025
 *      Author: alpha
 */
#include "main.h"

#ifndef INC_CMD_PARSER_H_
#define INC_CMD_PARSER_H_

#define CMD_UP         0x08
#define CMD_DOWN       0x10
#define CMD_LEFT       0x04
#define CMD_RIGHT      0x02

int parse_command(uint8_t *cmd, uint8_t *output);

#endif /* INC_CMD_PARSER_H_ */
