#ifndef QUEUE_H
#define QUEUE_H

typedef struct Node {
  double value;
  struct Node *prev;
  struct Node *next;
} Node;

typedef struct {
  Node *head;
  Node *tail;
} Queue;

Queue new_queue();
void push(Queue *, double);
double pop(Queue *);
double peek(Queue *);

#endif