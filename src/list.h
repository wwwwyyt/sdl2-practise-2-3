#ifndef LIST_H
#define LIST_H

#include "common.h"

struct ListNode {
  void *data;
  struct ListNode *next;
};

typedef struct ListNode ListNode;

typedef struct {
  ListNode *head, *tail;
  size_t size;
} List;

void LIST_Create(List *list);
void LIST_push_back(List *list, void *data);

#endif
