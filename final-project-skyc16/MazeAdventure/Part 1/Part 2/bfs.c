#include "maze.h"
#include "queue.h"
#include <stdio.h>

int bfs_path(Maze *m, Position s, Position t, Position parent[MAX_ROW][MAX_COL]) {
    int visited[MAX_ROW][MAX_COL] = {0};        // 0=unseen, 1=queued/seen
    Queue q; q_init(&q);                        // ring-buffer queue

    q_push(&q, s);                              // start BFS at s
    visited[s.row][s.col] = 1;
    parent[s.row][s.col] = (Position){-1,-1};
    printf("Add->[%d, %d]\n", s.row, s.col);

    // 4-neighborhood: up, right, down, left
    int dr[4]={0,0,1,-1}, dc[4]={1,-1,0,0};

    while (!q_empty(&q)) {
        Position u; q_pop(&q, &u);
        printf("---remove-> [%d, %d]---\n", u.row, u.col);
        if (u.row==t.row && u.col==t.col) return 1;

        for (int k=0;k<4;k++){          // explore 4 neighbors
            int nr=u.row+dr[k], nc=u.col+dc[k];
            if (in_bounds(m,nr,nc) && is_open_cell(m,nr,nc) && !visited[nr][nc]){
                visited[nr][nc]=1;
                parent[nr][nc]=u;
                q_push(&q,(Position){nr,nc});
                printf("Add->[%d, %d]\n", nr, nc);
            }
        }
    }
    return 0;
}

int mark_path_with_plus(Maze *m, Position t, Position parent[MAX_ROW][MAX_COL]) {
    int steps=0;
    for (Position cur=t; cur.row!=-1; cur=parent[cur.row][cur.col]) {
        if (m->grid[cur.row][cur.col] == ' ') m->grid[cur.row][cur.col] = '+';
        steps++;
    }
    return steps;
}
