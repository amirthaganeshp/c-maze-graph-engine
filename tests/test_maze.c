#include "maze_graph.h"

#include <assert.h>
#include <stdio.h>

static void test_graph_creation_and_edges(void) {
    MazeGraph *g = maze_graph_create(3, 3);
    assert(g != NULL);
    assert(g->num_vertices == 9);
    assert(maze_graph_add_edge(g, 0, 1));
    assert(maze_graph_has_edge(g, 0, 1));
    assert(maze_graph_has_edge(g, 1, 0));
    assert(!maze_graph_add_edge(g, 0, 0));
    assert(!maze_graph_add_edge(g, 0, 99));
    maze_graph_free(g);
}

static void test_generated_maze_solvable_and_bfs_optimal(void) {
    MazeGraph *g = maze_graph_create(10, 10);
    assert(g != NULL);
    maze_generate_dfs(g, 42U);

    int goal = g->num_vertices - 1;
    SearchResult bfs = maze_solve_bfs(g, 0, goal);
    SearchResult dfs = maze_solve_dfs(g, 0, goal);
    SearchResult astar = maze_solve_astar(g, 0, goal);

    assert(bfs.found);
    assert(dfs.found);
    assert(astar.found);
    assert(bfs.path[0] == 0);
    assert(bfs.path[bfs.path_len - 1] == goal);
    assert(bfs.path_len == astar.path_len);
    assert(bfs.path_len <= dfs.path_len);

    search_result_free(&bfs);
    search_result_free(&dfs);
    search_result_free(&astar);
    maze_graph_free(g);
}

static void test_disconnected_goal_returns_not_found(void) {
    MazeGraph *g = maze_graph_create(2, 2);
    assert(g != NULL);
    assert(maze_graph_add_edge(g, 0, 1));
    SearchResult res = maze_solve_bfs(g, 0, 3);
    assert(!res.found);
    assert(res.path == NULL);
    search_result_free(&res);
    maze_graph_free(g);
}

int main(void) {
    test_graph_creation_and_edges();
    test_generated_maze_solvable_and_bfs_optimal();
    test_disconnected_goal_returns_not_found();
    printf("All C maze_graph unit tests passed.\n");
    return 0;
}
