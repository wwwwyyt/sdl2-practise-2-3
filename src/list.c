#include "list.h"

void LIST_Create(List *list) {
  if (!list) return;
  memset(list, 0, sizeof(List));
}

void LIST_push_back(List *list, void *data) {
  ListNode *nNode = (ListNode *)malloc(sizeof(ListNode));
  nNode->data = data; nNode->next = NULL;
  if (!list->size) {
    list->head = list->tail = nNode;
    ++list->size;
    return;
  }
  list->tail->next = nNode;
  list->tail = list->tail->next;
  ++list->size;
}

/* void LIST_test() { */
/*   List *list = (List *)malloc(sizeof(List)); */
/*   LIST_Create(list);   */
/*   for (int i = 0; i < 5; ++i) { */
/*     int *data = (int *)malloc(sizeof(int)); */
/*     *data = i; */
/*     LIST_push_back(list, data); */
/*   } */
/*   for (ListNode *p = list->head; p != NULL; p = p->next) { */
/*     printf("%d\n", *(int *)(p->data)); */
/*   }   */
/* } */

/* int main() { */
/*   LIST_test(); */
/*   return 0; */
/* } */
