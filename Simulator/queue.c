

#include "queue.h"

void queue_init(TelemetryQueue *queue) {

    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
    queue->closed = 0;

    InitializeCriticalSection(&queue->lock);

    InitializeConditionVariable(&queue->not_empty);
    InitializeConditionVariable(&queue->not_full);
}

int queue_push(TelemetryQueue *queue, Telemetry data) {

    EnterCriticalSection(&queue->lock);

    while (queue->count == QUEUE_CAPACITY && !queue->closed) {
        SleepConditionVariableCS(
            &queue->not_full,
            &queue->lock,
            INFINITE
        );
    }

    if (queue->closed) {
        LeaveCriticalSection(&queue->lock);
        return 0;
    }

    queue->items[queue->rear] = data;
    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->count++;

    WakeConditionVariable(&queue->not_empty);

    LeaveCriticalSection(&queue->lock);

    return 1;
}

int queue_pop(TelemetryQueue *queue, Telemetry *data) {

    EnterCriticalSection(&queue->lock);

    while (queue->count == 0 && !queue->closed) {
        SleepConditionVariableCS(
            &queue->not_empty,
            &queue->lock,
            INFINITE
        );
    }

    if (queue->count == 0 && queue->closed) {
        LeaveCriticalSection(&queue->lock);
        return 0;
    }

    *data = queue->items[queue->front];

    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->count--;

    WakeConditionVariable(&queue->not_full);

    LeaveCriticalSection(&queue->lock);

    return 1;
}

void queue_close(TelemetryQueue *queue) {

    EnterCriticalSection(&queue->lock);

    queue->closed = 1;

    WakeAllConditionVariable(&queue->not_empty);
    WakeAllConditionVariable(&queue->not_full);

    LeaveCriticalSection(&queue->lock);
}

void queue_destroy(TelemetryQueue *queue) {
    DeleteCriticalSection(&queue->lock);
}
