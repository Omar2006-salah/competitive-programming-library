// 0-1 BFS: shortest paths when every edge weight is 0 or 1
// A deque replaces the priority queue: a 0-weight edge pushes to the front, a
// 1-weight edge pushes to the back, so the deque stays sorted by distance.
// REVIEW: the note stores this as a lambda that closes over `adj` and `dis`;
// I added the two declarations so the file stands alone.
// Complexity: O(n + m).
// Source: Notion note "Dijkstra and 0-1 BFS"

#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int,int>>> adj; // {to, weight}, filled by the caller
vector<int> dis;                    // shortest distances, filled by zero_one_bfs

void run_01bfs() {
    // adj and dis come from the surrounding solution

auto zero_one_bfs = [&](int src)
    {
        deque<int> pq;
        pq.push_front(src);
        dis[src] = 0;
        while (!pq.empty())
        {
            int node = pq.front();
            pq.pop_front();
            for (auto [near, cost] : adj[node])
            {
                if (dis[near] > dis[node] + cost)
                {
                    dis[near] = dis[node] + cost;
                    if (cost)
                    {
                        pq.push_back(near);
                    }
                    else
                    {
                        pq.push_front(near);
                    }
                }
            }
        }
    };

}
