#ifndef EDGELINK_BOARD_H
#define EDGELINK_BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define BOARD_SAMPLE_INTERVAL_MS 1000U

void Board_Init(void);
void Board_SamplingStart(void);
bool Board_TakeSamplingTick(void);
void Board_SamplingComplete(void);
uint32_t Board_MissedSampleCount(void);
uint32_t Board_ButtonEventCount(void);
void Board_WaitForEvent(void);
void Board_DelayMs(uint32_t ms);
void Board_StatusLedToggle(void);
bool Board_UserButtonPressed(void);

#endif
