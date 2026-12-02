
#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "sensor.h"

// Checks whether telemetry readings are valid.
int validate_telemetry(Telemetry data);

// Detects unusual aircraft measurements.
void detect_anomalies(Telemetry data);

#endif
