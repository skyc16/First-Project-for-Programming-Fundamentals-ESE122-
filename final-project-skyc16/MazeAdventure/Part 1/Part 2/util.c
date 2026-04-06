#include "util.h"
#include <stdlib.h>
#include <time.h>
#include <conio.h> 

void seed_rng(void) { srand((unsigned)time(NULL)); }

Position random_start(const Maze *m) {
    // random cell
    for (int tries = 0; tries < 10000; ++tries) {
        int r = rand() % m->rows;
        int c = rand() % m->cols;
        if (is_open_cell(m, r, c)) return (Position){ r, c };
    }
    return (Position){ 1, 1 };
}

// for windows
void set_raw_mode(int enable) { (void)enable; } 
int  kbhit(void)               { return _kbhit(); }
int  getch(void)               { return _getch(); }
