#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d;
    if (!(cin >> n >> m >> s >> d)) return 0;

    vector<int> u(m), v(m);
    vector<long long> w(m);
    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];
    for (int i = 0; i < m; i++) cin >> w[i];

    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        adj[u[i]].push_back({v[i], w[i]});
    }

    const long long INF = (long long)4e18;
    vector<long long> dist(n + 1, INF);
    vector<int> parent(n + 1, -1);

    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [cur_d, cur] = pq.top();
        pq.pop();

        if (cur_d > dist[cur]) continue;
        if (cur == d) break;

        for (auto [nxt, cost] : adj[cur]) {
            if (dist[cur] + cost < dist[nxt]) {
                dist[nxt] = dist[cur] + cost;
                parent[nxt] = cur;
                pq.push({dist[nxt], nxt});
            }
        }
    }

    if (dist[d] == INF) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> path;
    for (int cur = d; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    cout << dist[d] << '\n';
    for (int i = 0; i < (int)path.size(); i++) {
        if (i > 0) cout << ' ';
        cout << path[i];
    }
    cout << '\n';

    return 0;
}