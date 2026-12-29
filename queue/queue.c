#include "queue.h"

/* 队列：循环数组，front 指向队首，rear 指向下一次写入位置。 */

/* 05 如影随形 */
int enqueue(TrailQueue *q, Position pos) {
    if (q->size >= CAPACITY) return 0;
    q->data[q->rear] = pos;
    q->rear = (q->rear + 1) % CAPACITY;
    ++q->size;
    return 1;
}

int dequeue(TrailQueue *q, Position *pos) {
    if (q->size <= 0) return 0;
    *pos = q->data[q->front];
    q->front = (q->front + 1) % CAPACITY;
    --q->size;
    return 1;
}
