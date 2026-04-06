#ifndef MAZE_H
#define MAZE_H

#define MAX_ROW 12
#define MAX_COL 20

// grid coords
typedef struct { int row, col; } Position;

typedef struct {
    int  rows, cols;                 
    char grid[MAX_ROW][MAX_COL];     // ASCII 
} Maze;

// helpers
int  import_maze(Maze *m, const char *path);
void draw_maze(const Maze *m, Position p);      // print the maze grid to stdout
int  in_bounds(const Maze *m, int r, int c);
int  is_open_cell(const Maze *m, int r, int c); // serach if s or g
int  find_markers(const Maze *m, Position *s, Position *t); // find s and g


// part 2
int  bfs_path(Maze *m, Position s, Position t,  // return 1 if a path s->t exists, else 0
     Position parent[MAX_ROW][MAX_COL]);
int  mark_path_with_plus(Maze *m, Position t,   
    Position parent[MAX_ROW][MAX_COL]);
int  dfs_path(Maze *m, Position s, Position t);

#endif 
