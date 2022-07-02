#ifndef MAZE_GRAPH_H
#define MAZE_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct MazeGraph {
    int rows;
    int cols;
    int num_vertices;
    AdjNode **adj;
} MazeGraph;

typedef struct SearchResult {
    bool found;
    int nodes_visited;
    int path_len;
    int *path;
} SearchResult;

MazeGraph *maze_graph_create(int rows, int cols);
void maze_graph_free(MazeGraph *g);
bool maze_graph_add_edge(MazeGraph *g, int u, int v);
bool maze_graph_has_edge(const MazeGraph *g, int u, int v);

/* Carves a spanning-tree maze via iterative randomized DFS (seed-deterministic). */
void maze_generate_dfs(MazeGraph *g, unsigned int seed);

/* Graph pathfinding solvers (caller frees via search_result_free). */
SearchResult maze_solve_bfs(const MazeGraph *g, int start, int goal);
SearchResult maze_solve_dfs(const MazeGraph *g, int start, int goal);
SearchResult maze_solve_astar(const MazeGraph *g, int start, int goal);
void search_result_free(SearchResult *res);

void maze_print_ascii(const MazeGraph *g, const SearchResult *res);

#endif /* MAZE_GRAPH_H */
