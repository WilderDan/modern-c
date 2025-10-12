#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

Queue new_queue() {
  Queue q;
  q.head = NULL;
  q.tail = NULL;
  return q;
}

void push(Queue *qp, double value) {
  Node *n = malloc(sizeof(Node));
  n->value = value;
  n->prev = NULL;
  n->next = NULL;

  if (qp->head == NULL) {
    qp->head = n;
    qp->tail = n;
  } else {
    n->prev = qp->tail;
    qp->tail->next = n;
    qp->tail = n;
  }
}

double pop(Queue *qp) {
  double result = qp->head->value;

  Node *del = qp->head;
  if (qp->head == qp->tail) {
    qp->head = qp->tail = NULL;
  } else {
    qp->head = qp->head->next;
    qp->head->prev = NULL;
  }
  free(del);

  return result;
}

double peek(Queue *qp) { return qp->head->value; }