#ifndef UTIL_H
#define UTIL_H

#include "maze.h"

// random 
void seed_rng(void);
Position random_start(const Maze *m);


int  getch_raw(void);          
void set_raw_mode(int enable); 

#endif
