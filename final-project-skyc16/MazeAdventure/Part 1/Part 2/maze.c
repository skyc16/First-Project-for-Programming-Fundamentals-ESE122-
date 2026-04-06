#include "maze.h"
#include <stdio.h>
#include <string.h>

int import_maze(Maze *m, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;

    char line[256];
    int r = 0, maxc = 0;

    // read max row lines
    while (r < MAX_ROW && fgets(line, sizeof line, f)) {
        int len = (int)strcspn(line, "\r\n");
        if (len > MAX_COL) len = MAX_COL;

        for (int c = 0; c < len; c++)   m->grid[r][c] = line[c];    // copy characters
        for (int c = len; c < MAX_COL; c++) m->grid[r][c] = ' ';

        if (len > maxc) maxc = len;     // find widest line
        r++;
    }
    fclose(f);

    m->rows = r;
    m->cols = maxc;     // effective width
    return 1;
}

void draw_maze(const Maze *m, Position p) {
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            putchar(m->grid[r][c] ? m->grid[r][c] : ' ');
        }
        putchar('\n');
    }
}

int in_bounds(const Maze *m, int r, int c) {
    return r >= 0 && c >= 0 && r < m->rows && c < m->cols;
}

int is_open_cell(const Maze *m, int r, int c) {
    if (!in_bounds(m, r, c)) return 0;
    char ch = m->grid[r][c];
    return (ch == ' ' || ch == 's' || ch == 'g');
}

int find_markers(const Maze *m, Position *s, Position *t) {
    int fs = 0, ft = 0;
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            if (m->grid[r][c] == 's') { s->row = r; s->col = c; fs = 1; }
            if (m->grid[r][c] == 'g') { t->row = r; t->col = c; ft = 1; }
        }
    }
    return fs && ft;
}
