#include <bits/stdc++.h>
using namespace std;

#define int long long

int component = 0;
vector<vector<int>> graph;
vector<vector<int>> original;
vector<int> indegree;
vector<int> mark;
vector<int> vis;

void dfs(int v) {
  vis[v] = 1;
  mark[v] = component;
  for (auto child : original[v]) {
    if (vis[child]) continue;
    dfs(child);
  }
}

void kahnTopologicalSort(int n) {
  queue<int> q;

  for (auto i = 0; i < 2 * n; ++i) {
    if (indegree[i] == 0) {
      q.push(i);
    }
  }

  while (!q.empty()) {
    int current = q.front();
    q.pop();

    for (int neighbor : graph[current]) {
      indegree[neighbor]--;
      if (indegree[neighbor] == 0) {
        q.push(neighbor);
      }
    }
  }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while (tc--) {
      int n, m;
      cin >> n >> m;

      graph.assign(2 * n, {});
      original.assign(3 * n, {});
      indegree.assign(2 * n, 0);
      vis.assign(n, 0);
      mark.assign(n, 0);

      for (int i = 0; i < m; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        u--;
        v--;
        c--;

        int from = 2 * u + c;
        int to = 2 * v + (1 - c);
        graph[from].push_back(to);
        original[u].push_back(v);
        indegree[to]++;

        from = 2 * v + c;
        to = 2 * u + (1 - c);
        graph[from].push_back(to);
        original[v].push_back(u);
        indegree[to]++;
      }

      int ans = 0;
      component = 0;
      for (int i = 0; i < n; ++i) {
        if (!vis[i]) {
          component += 1;
          dfs(i);
        }
      }

      kahnTopologicalSort(n);

      vector<int> good(component + 1, 0);
      for (int i = 0; i < 2 * n; ++i) {
        if (indegree[i] > 0) {
          good[mark[i / 2]] = 1;
        }
      }

      for (int i = 0; i < good.size(); ++i) ans += good[i];

      cout << ans << endl;
    }


    return 0;
}

/*
 * WRITE STUFFS DOWN
 * DON'T GET STUCK ON ONE APPROACH
 */