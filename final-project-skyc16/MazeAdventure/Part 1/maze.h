#ifndef MAZE_H
#define MAZE_H

#include <stddef.h>

#define MAX_ROW 64
#define MAX_COL 64

typedef struct {
    int row, col;
} Position;

typedef struct {
    int rows, cols;
    char grid[MAX_ROW][MAX_COL];  // '*' = wall, ' ' = path, '0'..'9' = point tiles
} Maze;

int  import_maze(Maze *m, const char *file_path);
void print_maze(const Maze *m, Position cur, int score);
int  is_open_cell(const Maze *m, int r, int c);

#endif
