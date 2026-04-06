#include "maze.h"

static int seen[MAX_ROW][MAX_COL];
static int dr[4]={0,0,1,-1}, dc[4]={1,-1,0,0};
// returns 1 when path is found; while unwinding, mark '+'
static int dfs(Maze *m, int r, int c, int tr, int tc){
    if (r==tr && c==tc) return 1;
    seen[r][c]=1;
    // if bounds, wall, already seen then skip
    for (int k=0;k<4;k++){
        int nr=r+dr[k], nc=c+dc[k];
        if (nr<0||nc<0||nr>=m->rows||nc>=m->cols) continue;
        if (!is_open_cell(m,nr,nc) || seen[nr][nc]) continue;
        if (dfs(m,nr,nc,tr,tc)){
            if (m->grid[r][c]==' ') m->grid[r][c] = '+'; // mark path on the way back
            return 1;
        }
    }
    return 0;   // dead end
}

int dfs_path(Maze *m, Position s, Position t){  // reset visited grid
    for (int i=0;i<MAX_ROW;i++)
        for (int j=0;j<MAX_COL;j++)
            seen[i][j]=0;
    int ok = dfs(m,s.row,s.col,t.row,t.col);
    if (ok && m->grid[t.row][t.col]==' ') m->grid[t.row][t.col] = '+';
    return ok;
}
