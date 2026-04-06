#ifndef UTIL_H
#define UTIL_H

#include "maze.h"


void seed_rng(void);
Position random_start(const Maze *m);


int  kbhit(void);              // 1 if a key is waiting, else 0 
int  getch(void);              // one char
void set_raw_mode(int enable); 

#endif
