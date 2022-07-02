#include "maze_graph.h"

#include <stdlib.h>

static int in_bounds(const MazeGraph *g, int v) {
    return g != NULL && v >= 0 && v < g->num_vertices;
}

MazeGraph *maze_graph_create(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return NULL;
    }
    MazeGraph *g = malloc(sizeof(MazeGraph));
    if (!g) {
        return NULL;
    }
    g->rows = rows;
    g->cols = cols;
    g->num_vertices = rows * cols;
    g->adj = calloc((size_t)g->num_vertices, sizeof(AdjNode *));
    if (!g->adj) {
        free(g);
        return NULL;
    }
    return g;
}

void maze_graph_free(MazeGraph *g) {
    if (!g) {
        return;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        AdjNode *cur = g->adj[i];
        while (cur) {
            AdjNode *nxt = cur->next;
            free(cur);
            cur = nxt;
        }
    }
    free(g->adj);
    free(g);
}

bool maze_graph_has_edge(const MazeGraph *g, int u, int v) {
    if (!in_bounds(g, u) || !in_bounds(g, v)) {
        return false;
    }
    for (const AdjNode *cur = g->adj[u]; cur != NULL; cur = cur->next) {
        if (cur->vertex == v) {
            return true;
        }
    }
    return false;
}

static bool add_directed_edge(MazeGraph *g, int u, int v) {
    if (maze_graph_has_edge(g, u, v)) {
        return true;
    }
    AdjNode *node = malloc(sizeof(AdjNode));
    if (!node) {
        return false;
    }
    node->vertex = v;
    node->next = g->adj[u];
    g->adj[u] = node;
    return true;
}

bool maze_graph_add_edge(MazeGraph *g, int u, int v) {
    if (!in_bounds(g, u) || !in_bounds(g, v) || u == v) {
        return false;
    }
    return add_directed_edge(g, u, v) && add_directed_edge(g, v, u);
}

void maze_generate_dfs(MazeGraph *g, unsigned int seed) {
    if (!g || g->num_vertices <= 0) {
        return;
    }
    srand(seed);
    bool *visited = calloc((size_t)g->num_vertices, sizeof(bool));
    int *stack = malloc((size_t)g->num_vertices * sizeof(int));
    if (!visited || !stack) {
        free(visited);
        free(stack);
        return;
    }

    int top = 0;
    stack[top++] = 0;
    visited[0] = true;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (top > 0) {
        int cur = stack[top - 1];
        int r = cur / g->cols;
        int c = cur % g->cols;

        int neighbors[4];
        int n_cnt = 0;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr >= 0 && nr < g->rows && nc >= 0 && nc < g->cols) {
                int nv = nr * g->cols + nc;
                if (!visited[nv]) {
                    neighbors[n_cnt++] = nv;
                }
            }
        }

        if (n_cnt == 0) {
            top--;
        } else {
            int chosen = neighbors[rand() % n_cnt];
            maze_graph_add_edge(g, cur, chosen);
            visited[chosen] = true;
            stack[top++] = chosen;
        }
    }

    free(visited);
    free(stack);
}
