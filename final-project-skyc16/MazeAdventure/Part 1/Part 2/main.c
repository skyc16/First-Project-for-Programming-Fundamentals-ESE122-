#include "maze.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// maze grid
static void show(const Maze *m) {                 
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++)
            putchar(m->grid[r][c] ? m->grid[r][c] : ' ');
        putchar('\n');
    }
}
// a will be used by BFS, b will be used by DFS
int main(int argc, char **argv) {
    Maze a, b;
    if (!import_maze(&a, "maze.txt") || !import_maze(&b, "maze.txt")) {
        fprintf(stderr, "Failed to load maze.txt\n");
        return 1;
    }
    // determine start and goal
    Position s, t;
    if (!find_markers(&a, &s, &t)) {              
        if (argc >= 5) {
            s = (Position){ atoi(argv[1]), atoi(argv[2]) };
            t = (Position){ atoi(argv[3]), atoi(argv[4]) };
        } else {
            fprintf(stderr, "Put 's' and 'g' in maze.txt or pass start/end.\n");
            return 1;
        }
    }

    // bfs
    Position parent[MAX_ROW][MAX_COL];
    printf("=======================\nBFS log:\n");
    int found = bfs_path(&a, s, t, parent);
    int bfs_steps = 0;
    if (found) {
        bfs_steps = mark_path_with_plus(&a, t, parent);
        printf("find the path: [%d, %d]\n", t.row, t.col);
        show(&a);                                  // delete if you removed show()
    } else {
        printf("No BFS path.\n");
    }

    // dfs
    printf("\nDFS result:\n");
    int dfs_found = dfs_path(&b, s, t);
    int dfs_steps = 0;
    if (dfs_found) {
        for (int r = 0; r < b.rows; r++)
            for (int c = 0; c < b.cols; c++)
                if (b.grid[r][c] == '+') dfs_steps++;
        show(&b);                                  // delete if you removed show()
    } else {
        printf("No DFS path.\n");
    }

    printf("\nSteps: BFS=%d, DFS=%d\n", bfs_steps, dfs_steps);
    return 0;
}
