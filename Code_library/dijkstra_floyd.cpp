/********************************************************************************
* WARNING: Please do not remove or modify this comment block.
 *
 * Student Information:
 * Name: Zeyad Elmoghazy
 * Student ID: 900241661
 * Section Number: 1
 *
 * Instructions:
 * - Fill out your name, student ID, and section number above.
 * - This information is mandatory for the submission of your assignment.
 * - Do not modify this file beyond the specified tasks and guidelines.
 *
 ********************************************************************************/

#include "dijkstra.h"
#include "floyd.h"
#include "graph.h"
#include <vector>
#include <queue>

using namespace std;

/*
 * Assumptions (shared by all three functions):
 *  - readGraph() has already been called, so the globals n, adjList, and
 *    adjMatrix are initialised.
 *  - Edge weights are non-negative (required for Dijkstra's correctness).
 *  - 1e9 is used as the "infinity" sentinel for unreachable nodes, matching
 *    the initialisation in graph.cpp. Two sentinels added together (~2e9)
 *    still fit in a signed 32-bit int, so no overflow guard is needed in
 *    Floyd-Warshall.
 */

// Single-source shortest paths from `src` using Dijkstra's algorithm.
// Complexity: O((V + E) log V) using a binary-heap priority queue.
vector<int> dijkstra(int src) {
    vector<int> dist(n, 1e9);

    // Min-heap of (distance, node) so that the closest unsettled node is
    // always extracted first.
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // Lazy deletion: skip stale entries left in the heap after a better
        // distance to `u` was found.
        if (d > dist[u]) continue;

        // Relax every outgoing edge from u.
        for (auto [v, w] : adjList[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

// All-Pairs Shortest Paths by running Dijkstra from every source.
// Complexity: O(V * (V + E) log V). Faster than Floyd-Warshall on sparse
// graphs; here both algorithms must produce the same matrix.
vector<vector<int>> repeatedDijkstra() {
    vector<vector<int>> all(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        all[i] = dijkstra(i);

    return all;
}

// All-Pairs Shortest Paths via Floyd-Warshall dynamic programming.
// Complexity: O(V^3). For each intermediate node k, try to improve every
// pair (i, j) by routing through k.
vector<vector<int>> floydWarshall() {
    vector<vector<int>> dist = adjMatrix;

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    return dist;
}
