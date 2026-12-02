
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

    LARGE_INTEGER frequency; //Counter frequency supplied by Windows.

    ProcessingStats stats; //Stores our processing statistics.

    double processing_seconds; //Tracks time spent processing readings.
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

    LARGE_INTEGER start;
    LARGE_INTEGER end;

    double total_processing_ticks = 0.0;

    while (queue_pop(thread_data->queue, &data)) {

        // Start measuring this reading's processing time.
        QueryPerformanceCounter(&start);

        if (validate_telemetry(data)) {

            anomalies += detect_anomalies(data);
            processed++;

        } else {

            printf("[ERROR] Invalid telemetry received.\n");
            rejected++;
        }

        // Stop measuring this reading's processing time.
        QueryPerformanceCounter(&end);

        total_processing_ticks +=
            (double)(end.QuadPart - start.QuadPart);
    }

    thread_data->stats.processed = processed;
    thread_data->stats.rejected = rejected;
    thread_data->stats.anomalies = anomalies;

    thread_data->processing_seconds =
        total_processing_ticks /
        (double)thread_data->frequency.QuadPart;

    return 0;
}


int main(void) {

    srand((unsigned int)time(NULL));

    TelemetryQueue queue;
    queue_init(&queue);

    ThreadData thread_data = {0};
    thread_data.queue = &queue;

    if (!QueryPerformanceFrequency(&thread_data.frequency)) {
        printf("Failed to get performance counter frequency.\n");
        queue_destroy(&queue);
        return 1;
    }

    LARGE_INTEGER pipeline_start;
    LARGE_INTEGER pipeline_end;

    printf("Starting Flight Telemetry Processing Engine...\n");

    QueryPerformanceCounter(&pipeline_start);

    HANDLE producer = CreateThread(
        NULL, 0, producer_thread, &thread_data, 0, NULL
    );

    HANDLE consumer = CreateThread(
        NULL, 0, consumer_thread, &thread_data, 0, NULL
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

    // Wait for both threads to finish.
    WaitForSingleObject(producer, INFINITE);
    WaitForSingleObject(consumer, INFINITE);

    // Stop measuring total pipeline time.
    QueryPerformanceCounter(&pipeline_end);

    CloseHandle(producer);
    CloseHandle(consumer);

    // Calculate performance metrics.
    double pipeline_seconds =
        (double)(pipeline_end.QuadPart - pipeline_start.QuadPart) /
        (double)thread_data.frequency.QuadPart;

    int total_readings =
        thread_data.stats.processed + thread_data.stats.rejected;

    double pipeline_throughput = 0.0;
    double processing_throughput = 0.0;

    if (pipeline_seconds > 0) {
        pipeline_throughput = total_readings / pipeline_seconds;
    }

    if (thread_data.processing_seconds > 0) {
        processing_throughput =
            total_readings / thread_data.processing_seconds;
    }

    // Display performance report.
    printf("\n========== PERFORMANCE REPORT ==========\n");
    printf("Valid readings: %d\n", thread_data.stats.processed);
    printf("Rejected readings: %d\n", thread_data.stats.rejected);
    printf("Anomalies detected: %d\n", thread_data.stats.anomalies);
    printf("Total readings: %d\n", total_readings);
    printf("Pipeline execution time: %.6f seconds\n", pipeline_seconds);
    printf("Aggregate processing time: %.6f seconds\n",
           thread_data.processing_seconds);
    printf("Pipeline throughput: %.2f readings/second\n",
           pipeline_throughput);
    printf("Processing rate: %.2f readings/second\n",
           processing_throughput);
    printf("=========================================\n");

    queue_destroy(&queue);

    printf("\nFlight Telemetry Simulator stopped.\n");

    return 0;
}

