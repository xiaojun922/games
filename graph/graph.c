#include "graph.h"

/* 图：无权图 BFS 最短路 */

/* 09 赶往祭场。入队时标记，出队时记录，沿首次发现的前驱回溯。 */
int shortest_path(const Cave *g, int start, int end, int path[JUNCTIONS]) {
    int seen[JUNCTIONS] = {0};
    int parent[JUNCTIONS];
    int queue[JUNCTIONS];
    int head = 0, tail = 0;

    seen[start] = 1;
    parent[start] = -1;
    queue[tail++] = start;

    int found = 0;
    while (head < tail) {
        int u = queue[head++];
        visit_junction(u);
        if (u == end) {
            found = 1;
            break;
        }
        for (int j = 0; j < g->degree[u]; ++j) {
            int v = g->adj[u][j];
            if (!seen[v]) {
                seen[v] = 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }

    if (!found) return 0;

    int rev[JUNCTIONS], len = 0;
    for (int u = end; u != -1; u = parent[u]) {
        rev[len++] = u;
    }
    for (int i = 0; i < len; ++i) {
        path[i] = rev[len - 1 - i];
    }
    return len;
}
