/*
 * cmd_parser.c
 *
 *  Created on: Aug 11, 2025
 *      Author: alpha
 */

#include "cmd_parser.h"

const uint8_t HEADER = 0xFF;

static uint8_t calc_checksum(uint8_t *buf)
{
    uint8_t sum = 0;

    for (uint8_t i = 1; i < 6; i++)
    {
        sum += buf[i];
    }

    return (0XFF - sum);
}

int parse_command(uint8_t *cmd, uint8_t *output)
{
    if ( cmd[0] != HEADER && calc_checksum(cmd) != cmd[6])
        return;

    switch (cmd[3])
    {
        case CMD_UP:
            output[0] = CMD_UP;
            output[1] = cmd[5];
            break;

        case CMD_DOWN:
            output[0] = CMD_DOWN;
            output[1] = cmd[5];
            break;

        case CMD_LEFT:
            output[0] = CMD_LEFT;
            output[1] = cmd[4];
            break;

        case CMD_RIGHT:
            output[0] = CMD_RIGHT;
            output[1] = cmd[4];
            break;

        default:
            break;
    }

    return 0;
}
