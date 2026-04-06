#include "maze.h"
#include <stdio.h>
#include <ctype.h>

int import_maze(Maze *m, const char *file_path) {
    FILE *fp = fopen(file_path, "r");
    if (!fp) return 0;

    m->rows = 0; m->cols = 0;
    char line[256];
    while (fgets(line, sizeof line, fp)) {
        int c = 0;
        while (line[c] && line[c] != '\n') {
            m->grid[m->rows][c] = line[c];
            c++;
        }
        if (c > m->cols) m->cols = c;
        m->rows++;
        if (m->rows >= MAX_ROW) break;
    }
    fclose(fp);

    // normalize short lines with spaces
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            if (m->grid[r][c] == 0) m->grid[r][c] = ' ';
        }
    }
    return 1;
}

void print_maze(const Maze *m, Position cur, int score) {
    // clear screen 
    printf("\e[1;1H\e[2J");
    printf("Score: %d\n\n", score);
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            if (r == cur.row && c == cur.col) {
                putchar('L'); // lily the ant
            } else {
                putchar(m->grid[r][c] ? m->grid[r][c] : ' ');
            }
        }
        putchar('\n');
    }
}

int is_open_cell(const Maze *m, int r, int c) {
    if (r < 0 || c < 0 || r >= m->rows || c >= m->cols) return 0;
    return m->grid[r][c] != '*';
}
