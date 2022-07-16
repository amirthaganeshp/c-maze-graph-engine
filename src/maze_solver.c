#include "maze_graph.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void search_result_free(SearchResult *res) {
    if (!res) {
        return;
    }
    free(res->path);
    res->path = NULL;
    res->path_len = 0;
    res->found = false;
}

static SearchResult reconstruct_path(const int *parent, int start, int goal, int visited_cnt) {
    SearchResult res = {.found = true, .nodes_visited = visited_cnt, .path_len = 0, .path = NULL};
    int len = 0;
    for (int v = goal; v != -1; v = parent[v]) {
        len++;
        if (v == start) {
            break;
        }
    }
    res.path = malloc((size_t)len * sizeof(int));
    if (!res.path) {
        res.found = false;
        return res;
    }
    res.path_len = len;
    int idx = len - 1;
    for (int v = goal; v != -1; v = parent[v]) {
        res.path[idx--] = v;
        if (v == start) {
            break;
        }
    }
    return res;
}

SearchResult maze_solve_bfs(const MazeGraph *g, int start, int goal) {
    SearchResult empty = {.found = false, .nodes_visited = 0, .path_len = 0, .path = NULL};
    if (!g || start < 0 || goal < 0 || start >= g->num_vertices || goal >= g->num_vertices) {
        return empty;
    }

    bool *visited = calloc((size_t)g->num_vertices, sizeof(bool));
    int *parent = malloc((size_t)g->num_vertices * sizeof(int));
    int *queue = malloc((size_t)g->num_vertices * sizeof(int));
    if (!visited || !parent || !queue) {
        free(visited);
        free(parent);
        free(queue);
        return empty;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        parent[i] = -1;
    }

    int head = 0;
    int tail = 0;
    int visited_cnt = 0;
    visited[start] = true;
    queue[tail++] = start;

    bool found = false;
    while (head < tail) {
        int cur = queue[head++];
        visited_cnt++;
        if (cur == goal) {
            found = true;
            break;
        }
        for (const AdjNode *nb = g->adj[cur]; nb != NULL; nb = nb->next) {
            if (!visited[nb->vertex]) {
                visited[nb->vertex] = true;
                parent[nb->vertex] = cur;
                queue[tail++] = nb->vertex;
            }
        }
    }

    SearchResult out = found ? reconstruct_path(parent, start, goal, visited_cnt) : empty;
    if (!found) {
        out.nodes_visited = visited_cnt;
    }
    free(visited);
    free(parent);
    free(queue);
    return out;
}

SearchResult maze_solve_dfs(const MazeGraph *g, int start, int goal) {
    SearchResult empty = {.found = false, .nodes_visited = 0, .path_len = 0, .path = NULL};
    if (!g || start < 0 || goal < 0 || start >= g->num_vertices || goal >= g->num_vertices) {
        return empty;
    }

    bool *visited = calloc((size_t)g->num_vertices, sizeof(bool));
    int *parent = malloc((size_t)g->num_vertices * sizeof(int));
    int *stack = malloc((size_t)g->num_vertices * sizeof(int));
    if (!visited || !parent || !stack) {
        free(visited);
        free(parent);
        free(stack);
        return empty;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        parent[i] = -1;
    }

    int top = 0;
    int visited_cnt = 0;
    stack[top++] = start;

    bool found = false;
    while (top > 0) {
        int cur = stack[--top];
        if (visited[cur]) {
            continue;
        }
        visited[cur] = true;
        visited_cnt++;
        if (cur == goal) {
            found = true;
            break;
        }
        for (const AdjNode *nb = g->adj[cur]; nb != NULL; nb = nb->next) {
            if (!visited[nb->vertex]) {
                if (parent[nb->vertex] == -1 && nb->vertex != start) {
                    parent[nb->vertex] = cur;
                }
                stack[top++] = nb->vertex;
            }
        }
    }

    SearchResult out = found ? reconstruct_path(parent, start, goal, visited_cnt) : empty;
    if (!found) {
        out.nodes_visited = visited_cnt;
    }
    free(visited);
    free(parent);
    free(stack);
    return out;
}

static int manhattan(const MazeGraph *g, int a, int b) {
    int ar = a / g->cols, ac = a % g->cols;
    int br = b / g->cols, bc = b % g->cols;
    int dr = ar > br ? ar - br : br - ar;
    int dc = ac > bc ? ac - bc : bc - ac;
    return dr + dc;
}

SearchResult maze_solve_astar(const MazeGraph *g, int start, int goal) {
    SearchResult empty = {.found = false, .nodes_visited = 0, .path_len = 0, .path = NULL};
    if (!g || start < 0 || goal < 0 || start >= g->num_vertices || goal >= g->num_vertices) {
        return empty;
    }

    int n = g->num_vertices;
    int *g_score = malloc((size_t)n * sizeof(int));
    int *f_score = malloc((size_t)n * sizeof(int));
    int *parent = malloc((size_t)n * sizeof(int));
    bool *closed = calloc((size_t)n, sizeof(bool));
    bool *in_open = calloc((size_t)n, sizeof(bool));
    if (!g_score || !f_score || !parent || !closed || !in_open) {
        free(g_score);
        free(f_score);
        free(parent);
        free(closed);
        free(in_open);
        return empty;
    }

    for (int i = 0; i < n; i++) {
        g_score[i] = INT_MAX;
        f_score[i] = INT_MAX;
        parent[i] = -1;
    }
    g_score[start] = 0;
    f_score[start] = manhattan(g, start, goal);
    in_open[start] = true;

    int visited_cnt = 0;
    bool found = false;

    while (true) {
        int cur = -1;
        int best_f = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (in_open[i] && f_score[i] < best_f) {
                best_f = f_score[i];
                cur = i;
            }
        }
        if (cur == -1) {
            break;
        }
        in_open[cur] = false;
        closed[cur] = true;
        visited_cnt++;

        if (cur == goal) {
            found = true;
            break;
        }

        for (const AdjNode *nb = g->adj[cur]; nb != NULL; nb = nb->next) {
            int v = nb->vertex;
            if (closed[v]) {
                continue;
            }
            int tentative = g_score[cur] + 1;
            if (tentative < g_score[v]) {
                parent[v] = cur;
                g_score[v] = tentative;
                f_score[v] = tentative + manhattan(g, v, goal);
                in_open[v] = true;
            }
        }
    }

    SearchResult out = found ? reconstruct_path(parent, start, goal, visited_cnt) : empty;
    if (!found) {
        out.nodes_visited = visited_cnt;
    }
    free(g_score);
    free(f_score);
    free(parent);
    free(closed);
    free(in_open);
    return out;
}

void maze_print_ascii(const MazeGraph *g, const SearchResult *res) {
    if (!g) {
        return;
    }
    bool *on_path = calloc((size_t)g->num_vertices, sizeof(bool));
    if (on_path && res && res->found) {
        for (int i = 0; i < res->path_len; i++) {
            on_path[res->path[i]] = true;
        }
    }

    for (int c = 0; c < g->cols; c++) {
        printf("+---");
    }
    printf("+\n");

    for (int r = 0; r < g->rows; r++) {
        printf("|");
        for (int c = 0; c < g->cols; c++) {
            int u = r * g->cols + c;
            char mark = ' ';
            if (u == 0) {
                mark = 'S';
            } else if (u == g->num_vertices - 1) {
                mark = 'G';
            } else if (on_path && on_path[u]) {
                mark = '*';
            }
            bool east_open = (c + 1 < g->cols) && maze_graph_has_edge(g, u, u + 1);
            printf(" %c %s", mark, east_open ? " " : "|");
        }
        printf("\n");
        for (int c = 0; c < g->cols; c++) {
            int u = r * g->cols + c;
            bool south_open = (r + 1 < g->rows) && maze_graph_has_edge(g, u, u + g->cols);
            printf("+%s", south_open ? "   " : "---");
        }
        printf("+\n");
    }

    free(on_path);
}
