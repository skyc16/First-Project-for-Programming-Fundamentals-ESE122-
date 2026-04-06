#include "queue.h"

void q_init(Queue *q){ q->head = q->tail = q->size = 0; } // start with no elements
int q_empty(const Queue *q){ return q->size == 0; }
int q_push(Queue *q, Position p){
    if (q->size >= (int)(sizeof q->data / sizeof q->data[0])) return 0;
    q->data[q->tail] = p;   // store at tail
    q->tail = (q->tail + 1) % (MAX_ROW*MAX_COL);    
    q->size++;
    return 1;
}
int q_pop(Queue *q, Position *out){
    if (q_empty(q)) return 0;
    *out = q->data[q->head];
    q->head = (q->head + 1) % (MAX_ROW*MAX_COL);
    q->size--;
    return 1;
}
