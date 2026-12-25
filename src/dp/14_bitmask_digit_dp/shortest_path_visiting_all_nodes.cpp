/**
 * @file shortest_path_visiting_all_nodes.cpp
 * @brief LeetCode 847: Shortest Path Visiting All Nodes.
 *
 * Problem: Shortest Path Visiting All Nodes
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/shortest-path-visiting-all-nodes/
 *
 * You have an undirected, connected graph of n nodes labeled from 0 to n - 1. You are given an array graph where graph[i] is a list of all the nodes connected with node i by an edge.
 *
 * Return the length of the shortest path that visits every node. You may start and stop at any node, you may revisit nodes multiple times, and you may reuse edges.
 *
 *  
 *
 * Example 1:
 *
 * Input: graph = [[1,2,3],[0],[0],[0]]
 * Output: 4
 * Explanation: One possible path is [1,0,2,0,3]
 *
 * Example 2:
 *
 * Input: graph = [[1],[0,2,4],[1,3,4],[2],[1,2]]
 * Output: 4
 * Explanation: One possible path is [0,1,4,2,3]
 *
 *  
 *
 * Constraints:
 *
 * - n == graph.length
 *
 * - 1 <= n <= 12
 *
 * - 0 <= graph[i].length < n
 *
 * - graph[i] does not contain i.
 *
 * - If graph[a] contains b, then graph[b] contains a.
 *
 * - The input graph is always connected.
 */

#include <string>
#include <vector>
#include <queue>
#include <utility>

/**
 * State:     dist[mask][v] = length of the shortest path that ends at
 *            node v and has visited exactly the nodes whose bits are
 *            set in mask (bit u set means node u was visited).
 *            BFS over these states, since every edge costs 1 and the
 *            first time a full mask is reached is the shortest length.
 * Recurrence: from state (mask, v) at distance d, each neighbour u of v
 *            gives state (mask | bit(u), u) at distance d + 1, if that
 *            state was not reached before (revisiting nodes is allowed,
 *            so mask may stay the same).
 * Base case: dist[bit(v)][v] = 0 for every start node v - the path may
 *            start anywhere, so seed the queue with all of them.
 * Answer:    the distance of the first dequeued state whose mask has
 *            all n bits set.
 *
 * Example: graph = [[1],[0,2],[1]] (a line 0-1-2)
 *          distance 0: (001,0), (010,1), (100,2)
 *          distance 1: (011,1), (011,0), (110,2), (110,1)
 *          distance 2: (111,2) reached from (011,1)  ->  answer 2
 *          (path 0 -> 1 -> 2)
 */
class Solution
{
public:
    int shortestPathLength(std::vector<std::vector<int>>& graph)
    {
        int n = (int)graph.size();
        int fullMask = (1 << n) - 1;

        // dist[mask][v], -1 = state not reached yet
        std::vector<std::vector<int>> dist(1 << n, std::vector<int>(n, -1));
        std::queue<std::pair<int, int>> q; // (mask, node)

        for (int v = 0; v < n; ++v)
        {
            dist[1 << v][v] = 0;
            q.push({1 << v, v});
        }

        while (!q.empty())
        {
            auto [mask, v] = q.front();
            q.pop();

            if (mask == fullMask)
                return dist[mask][v];

            for (int u : graph[v])
            {
                int nextMask = mask | (1 << u);
                if (dist[nextMask][u] == -1)
                {
                    dist[nextMask][u] = dist[mask][v] + 1;
                    q.push({nextMask, u});
                }
            }
        }

        return 0; // unreachable: the graph is connected
    }
};
