# ESE 124 Final Project - Maze Solver

## Overview
This project is a maze-solving program that uses*Depth-First Search (DFS) and Breadth-First Search (BFS) to find a path from a start position to a goal position in a maze. The maze is represented as a grid/graph, and the algorithms explore possible routes until the goal is found.

The program demonstrates how both DFS and BFS can be applied to pathfinding problems, while also showing the difference between simply finding a path and finding the shortest path.

---

## Algorithm Description

### What the algorithm does
The algorithm finds a path through the maze by exploring the grid from the start position to the goal position. It checks neighboring cells, avoids revisiting already explored positions, and marks the valid path once the goal is reached.

### Step-by-step explanation
1. Start at `s` and mark it as visited.
2. Explore each neighboring position one at a time.
3. If a path reaches `g`, trace back and mark that path with `+`.
4. If all neighboring positions fail, backtrack and continue searching elsewhere.

---

## DFS and BFS in This Project

### DFS Implementation
DFS is implemented in:

```c
int dfs_path(Maze *m, Position s, Position t)
