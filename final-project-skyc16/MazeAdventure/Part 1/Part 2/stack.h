#ifndef STACK_H
#define STACK_H
#include "maze.h"

typedef struct {
    Position data[ MAX_ROW*MAX_COL ];       // storage for positions
    int top;        // next free slot (size of stack)
} Stack;

void s_init(Stack *s);
int  s_empty(const Stack *s);
int  s_push(Stack *s, Position p);
int  s_pop(Stack *s, Position *out);

#endif
