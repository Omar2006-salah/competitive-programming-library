// Dijkstra with a priority queue (single source, non-negative weights)
// Pop the closest unvisited node, relax its edges, push improved distances.
// The `vis` check skips stale queue entries, which is what keeps the loop
// O(m log n) instead of reprocessing nodes.
// Source: Notion note "Very Easy Problem Shortest Path" (the note's own code
// for the Dijkstra note "Dijkstra and 0-1 BFS")

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
#define read                          \
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
const int MOD = 1e9 + 7;
int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};
// ============ MAIN SOLUTION ============
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<ll> dis(n + 1);
    vector<bool> vis(n + 1, false);
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }
    auto dijkstra = [&](int src)
    {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, src});
        while (!pq.empty())
        {
            auto [cost, node] = pq.top();
            pq.pop();
            if (vis[node])
                continue;
            vis[node] = true;
            dis[node] = cost;
            for (auto &[near, value] : adj[node])
            {
                if (!vis[near])
                {
                    pq.push({cost + value, near});
                }
            }
        }
    };
    dijkstra(1);
    for(int i = 1; i <= n; i++){
        cout << dis[i] << " ";
    }
}
int main()
{
    Omar_Salah;
     //read
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
