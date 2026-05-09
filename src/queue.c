/*
My implementation of circular queue.
*/

#include "common.h"
#include "queue.h"

/*
Desc: Create a queue with a size.
The user should free the queue manually with QUE_DestroyQueue().
*/
void QUE_CreateQueue(Queue *queue, size_t size) {
  if (!queue) {
    SDL_SetError("Pointer to queue is null.");
  }
  if (!size) {
    SDL_SetError("Queue size could not be zero.");
  }

  memset(queue, 0, sizeof(Queue));
  queue->q = malloc(size * sizeof(void *));
  if (queue->q) memset(queue->q, 0, size * sizeof(void *));
  queue->size = size;
}

/*
Desc: Free the space allocated to the member 'q' of Queue.
*/
void QUE_DestroyQueue(Queue *queue) {
  free(queue->q);
}

/*
Desc: Push an item into a queue.
Return -1 if the queue is full, 0 for success.
*/
int QUE_push(Queue *queue, void *item) {
  if (!queue) {
    SDL_SetError("Pointer to queue is null.");
    return -1;
  }
  if (queue->head == queue->tail && queue->cnt == queue->size) {
    return -1;
  }
  queue->q[queue->head] = item;
  queue->cnt += 1;
  queue->head = (queue->head + 1) % queue->size;
  return 0;
}

/*
Desc: Pop an item from a queue.
Return a (void *) pointer to the item if success, and NULL for failed.
*/
void * QUE_pop(Queue *queue) {
  if (!queue) {
    SDL_SetError("Pointer to queue is null.");
    return NULL;
  }
  if (queue->head == queue->tail && queue->cnt == 0) {
    return NULL;
  }
  void *item = queue->q[queue->tail];
  queue->q[queue->tail] = NULL;  // put the popped item to NULL
  queue->cnt -= 1;
  queue->tail = (queue->tail + 1) % queue->size;
  return item;
}

void QUE_test(void) {
  Queue queue;
  QUE_CreateQueue(&queue, 3);
  int a = 1, b = 2, c = 3, d = 4;
  printf("cnt = %ld\n", queue.cnt);
  QUE_push(&queue, &a);
  printf("cnt = %ld\n", queue.cnt);
  QUE_push(&queue, &b);
  printf("cnt = %ld\n", queue.cnt);
  QUE_push(&queue, &c);
  printf("cnt = %ld\n", queue.cnt);
  QUE_push(&queue, &d);
  printf("cnt = %ld\n", queue.cnt);

  for (int i = 0; i < 4; ++i) {
    int *item = (int *)QUE_pop(&queue);
    if (!item) {
      printf("NULL\n");
      continue;
    }
    printf("%d %d\n", *item, i);
  }

  printf("cnt = %ld\n", queue.cnt);
  QUE_push(&queue, &a);
  QUE_push(&queue, &b);
  printf("cnt = %ld\n", queue.cnt);  
  QUE_pop(&queue);
  printf("cnt = %ld\n", queue.cnt);
  
  QUE_DestroyQueue(&queue);
}
