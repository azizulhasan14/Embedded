#ifndef EDGELINK_TELEMETRY_QUEUE_H
#define EDGELINK_TELEMETRY_QUEUE_H

#include "telemetry.h"
#include <stdint.h>

#define TELEMETRY_QUEUE_CAPACITY 8U

typedef enum {
  TELEMETRY_QUEUE_OK = 0,
  TELEMETRY_QUEUE_EMPTY,
  TELEMETRY_QUEUE_FULL,
  TELEMETRY_QUEUE_INVALID_ARGUMENT
} TelemetryQueueStatus;

typedef struct {
  TelemetryRecord records[TELEMETRY_QUEUE_CAPACITY];
  uint8_t head;
  uint8_t tail;
  uint8_t count;
  uint32_t overflow_count;
} TelemetryQueue;

void TelemetryQueue_Init(TelemetryQueue *queue);
TelemetryQueueStatus TelemetryQueue_Push(TelemetryQueue *queue,
                                         const TelemetryRecord *record);
TelemetryQueueStatus TelemetryQueue_Pop(TelemetryQueue *queue,
                                        TelemetryRecord *record);
uint8_t TelemetryQueue_Count(const TelemetryQueue *queue);
uint32_t TelemetryQueue_OverflowCount(const TelemetryQueue *queue);

#endif
