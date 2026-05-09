#ifndef QUEUE_H
#define QUEUE_H

#include "common.h"

typedef struct {
  void **q;
  size_t size;
  size_t cnt;
  int head, tail;
} Queue;

void QUE_CreateQueue(Queue *queue, size_t size);
void QUE_DestroyQueue(Queue *queue);
int QUE_push(Queue *queue, void *item);
void * QUE_pop(Queue *queue);

void QUE_test(void);

#endif
