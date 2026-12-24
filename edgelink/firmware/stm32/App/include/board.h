#ifndef EDGELINK_BOARD_H
#define EDGELINK_BOARD_H

#include <stdbool.h>
#include <stdint.h>

void Board_Init(void);
void Board_DelayMs(uint32_t ms);
void Board_StatusLedToggle(void);
bool Board_UserButtonPressed(void);

#endif
