

#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "sensor.h"

typedef struct {
    int processed;
    int rejected;
    int anomalies;
} ProcessingStats;

int validate_telemetry(Telemetry data);

int detect_anomalies(Telemetry data);

#endif
