#include "telemetry_queue.h"

#include <stddef.h>
#include <string.h>

void TelemetryQueue_Init(TelemetryQueue *queue) {
  if (queue != NULL) {
    memset(queue, 0, sizeof(*queue));
  }
}

TelemetryQueueStatus TelemetryQueue_Push(TelemetryQueue *queue,
                                         const TelemetryRecord *record) {
  if (queue == NULL || record == NULL) {
    return TELEMETRY_QUEUE_INVALID_ARGUMENT;
  }
  if (queue->count == TELEMETRY_QUEUE_CAPACITY) {
    if (queue->overflow_count != UINT32_MAX) {
      ++queue->overflow_count;
    }
    return TELEMETRY_QUEUE_FULL;
  }

  queue->records[queue->tail] = *record;
  queue->tail = (uint8_t)((queue->tail + 1U) % TELEMETRY_QUEUE_CAPACITY);
  ++queue->count;
  return TELEMETRY_QUEUE_OK;
}

TelemetryQueueStatus TelemetryQueue_Pop(TelemetryQueue *queue,
                                        TelemetryRecord *record) {
  if (queue == NULL || record == NULL) {
    return TELEMETRY_QUEUE_INVALID_ARGUMENT;
  }
  if (queue->count == 0U) {
    return TELEMETRY_QUEUE_EMPTY;
  }

  *record = queue->records[queue->head];
  queue->head = (uint8_t)((queue->head + 1U) % TELEMETRY_QUEUE_CAPACITY);
  --queue->count;
  return TELEMETRY_QUEUE_OK;
}

uint8_t TelemetryQueue_Count(const TelemetryQueue *queue) {
  return queue == NULL ? 0U : queue->count;
}

uint32_t TelemetryQueue_OverflowCount(const TelemetryQueue *queue) {
  return queue == NULL ? 0U : queue->overflow_count;
}
