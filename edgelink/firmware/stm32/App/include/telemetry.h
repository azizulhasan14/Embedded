#ifndef EDGELINK_TELEMETRY_H
#define EDGELINK_TELEMETRY_H

#include <stdint.h>

typedef struct {
  uint32_t sequence;
  int32_t temperature_tenths_c;
  uint32_t pressure_pa;
} TelemetryRecord;

#endif
