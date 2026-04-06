#ifndef QUEUE_H
#define QUEUE_H
#include "maze.h"

typedef struct {
    Position data[ MAX_ROW*MAX_COL ];
    int head, tail, size;   // index to pop 
} Queue;

void q_init(Queue *q);  //empty queue
int  q_empty(const Queue *q);
int  q_push(Queue *q, Position p);  // enqueue one position at the trail 
int  q_pop(Queue *q, Position *out);    // dequeue one position from the head 

#endif
