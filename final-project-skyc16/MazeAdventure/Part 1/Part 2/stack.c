#include "stack.h"

void s_init(Stack *s){ s->top = 0; }
int  s_empty(const Stack *s){ return s->top == 0; }     // return non-zero if the stack is empty
int  s_push(Stack *s, Position p){      // push one position onto the stack
    if (s->top >= (int)(sizeof s->data / sizeof s->data[0])) return 0;
    s->data[s->top++] = p;
    return 1;
}
int  s_pop(Stack *s, Position *out){
    if (s_empty(s)) return 0;
    *out = s->data[--s->top];
    return 1;
}
