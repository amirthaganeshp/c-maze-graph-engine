#include "maze_graph.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    int rows = (argc > 1) ? atoi(argv[1]) : 8;
    int cols = (argc > 2) ? atoi(argv[2]) : 12;
    unsigned int seed = (argc > 3) ? (unsigned int)atoi(argv[3]) : 42U;

    MazeGraph *g = maze_graph_create(rows, cols);
    if (!g) {
        fprintf(stderr, "Failed to allocate maze (%dx%d)\n", rows, cols);
        return 1;
    }

    maze_generate_dfs(g, seed);
    int goal = g->num_vertices - 1;

    SearchResult bfs = maze_solve_bfs(g, 0, goal);
    SearchResult dfs = maze_solve_dfs(g, 0, goal);
    SearchResult astar = maze_solve_astar(g, 0, goal);

    printf("Maze %dx%d (seed=%u)\n", rows, cols, seed);
    printf("BFS   : found=%d path_len=%d visited=%d\n", bfs.found, bfs.path_len, bfs.nodes_visited);
    printf("DFS   : found=%d path_len=%d visited=%d\n", dfs.found, dfs.path_len, dfs.nodes_visited);
    printf("A*    : found=%d path_len=%d visited=%d\n\n", astar.found, astar.path_len, astar.nodes_visited);

    maze_print_ascii(g, &bfs);

    search_result_free(&bfs);
    search_result_free(&dfs);
    search_result_free(&astar);
    maze_graph_free(g);
    return 0;
}
