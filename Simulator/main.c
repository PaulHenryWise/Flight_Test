
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "sensor.h"
#include "queue.h"
#include "processor.h"

#define TOTAL_READINGS 100

typedef struct {
    TelemetryQueue *queue;
} ThreadData;

// Producer: generates aircraft telemetry.
DWORD WINAPI producer_thread(LPVOID argument) {

    ThreadData *thread_data = (ThreadData *)argument;

    double elapsed_seconds = 0.0;

    for (int i = 0; i < TOTAL_READINGS; i++) {

        Telemetry data = generate_telemetry(elapsed_seconds);

        if (!queue_push(thread_data->queue, data)) {
            break;
        }

        elapsed_seconds += 0.1;

        Sleep(100);
    }

    printf("Producer finished generating telemetry.\n");

    queue_close(thread_data->queue);

    return 0;
}

// Consumer: retrieves and processes telemetry.
DWORD WINAPI consumer_thread(LPVOID argument) {

    ThreadData *thread_data = (ThreadData *)argument;

    Telemetry data;

    int processed = 0;
    int rejected = 0;
    int anomalies = 0;

    while (queue_pop(thread_data->queue, &data)) {
    if (validate_telemetry(data)) {

    anomalies += detect_anomalies(data);

    processed++;

} else {

    printf("[ERROR] Invalid telemetry received.\n");

    rejected++;
}
    }

    
    printf("\nProcessing complete.\n");
    printf("Valid readings: %d\n", processed);
    printf("Rejected readings: %d\n", rejected);
    printf("Anomalies detected: %d\n", anomalies);

    return 0;
}

int main(void) {

    srand((unsigned int)time(NULL));

    TelemetryQueue queue;

    queue_init(&queue);

    ThreadData thread_data;
    thread_data.queue = &queue;

    printf("Starting Flight Telemetry Processing Engine...\n");

    HANDLE producer = CreateThread(
        NULL,
        0,
        producer_thread,
        &thread_data,
        0,
        NULL
    );

    HANDLE consumer = CreateThread(
        NULL,
        0,
        consumer_thread,
        &thread_data,
        0,
        NULL
    );

    if (producer == NULL || consumer == NULL) {

        printf("Failed to create threads.\n");

        queue_close(&queue);

        if (producer != NULL) {
            WaitForSingleObject(producer, INFINITE);
            CloseHandle(producer);
        }

        if (consumer != NULL) {
            WaitForSingleObject(consumer, INFINITE);
            CloseHandle(consumer);
        }

        queue_destroy(&queue);

        return 1;
    }

    WaitForSingleObject(producer, INFINITE);
    WaitForSingleObject(consumer, INFINITE);

    CloseHandle(producer);
    CloseHandle(consumer);

    queue_destroy(&queue);

    printf("Flight Telemetry Simulator stopped.\n");

    return 0;
}
