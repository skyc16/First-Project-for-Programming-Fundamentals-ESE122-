#include "maze.h"
#include "util.h"
#include <stdio.h>
#include <time.h>

static int consume_points(Maze *m, Position cur) {
    char ch = m->grid[cur.row][cur.col];
    if (ch >= '0' && ch <= '9') {
        int v = ch - '0';
        m->grid[cur.row][cur.col] = ' ';
        return v;
    }
    return 0;
}

int main(void) {
    Maze mz;
    if (!import_maze(&mz, "maze.txt")) {
        fprintf(stderr, "Failed to load maze.txt\n");
        return 1;
    }
    seed_rng();

    Position cur = random_start(&mz);
    int score = 0;

    set_raw_mode(1);
    time_t t0 = time(NULL);         // timer

    while (difftime(time(NULL), t0) < 60.0) {
        print_maze(&mz, cur, score);
        score += consume_points(&mz, cur);

        int ch = getch_raw();
        if (ch == 'q' || ch == 'Q') break;

        // WASD and movements
        int nr = cur.row, nc = cur.col;
        if (ch == 'w' || ch == 'W') nr--;
        else if (ch == 's' || ch == 'S') nr++;
        else if (ch == 'a' || ch == 'A') nc--;
        else if (ch == 'd' || ch == 'D') nc++;
        else if (ch == 27) { // arrow keys: ESC [ A/B/C/D
            int a = getch_raw();
            int b = getch_raw();
            if (a == '[') {
                if (b == 'A') nr--;
                else if (b == 'B') nr++;
                else if (b == 'C') nc++;
                else if (b == 'D') nc--;
            }
        }
        // move only if target cell is open (not a wall)
        if (is_open_cell(&mz, nr, nc)) { cur.row = nr; cur.col = nc; }
    }

    set_raw_mode(0);
    print_maze(&mz, cur, score);
    printf("\nTime up! Final score: %d\n", score);
    return 0;
}
