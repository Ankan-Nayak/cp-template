#include <bits/stdc++.h>
using namespace std;

vector<int> topoSortKahn(int V, vector<vector<int>>& adj) {
    vector<int> indegree(V, 0);
    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            indegree[v]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> ans;
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        ans.push_back(node);

        for (int nxt : adj[node]) {
            indegree[nxt]--;
            if (indegree[nxt] == 0) q.push(nxt);
        }
    }

    // if ans.size() != V, the graph has a cycle
    return ans;
}

int main() {
    int V = 6;
    vector<vector<int>> adj(V);
    // edges: u -> v
    adj[5].push_back(2);
    adj[5].push_back(0);
    adj[4].push_back(0);
    adj[4].push_back(1);
    adj[2].push_back(3);
    adj[3].push_back(1);

    vector<int> res = topoSortKahn(V, adj);

    if ((int)res.size() != V) {
        cout << "Cycle detected, no topological order" << endl;
    } else {
        for (int x : res) cout << x << " ";
        cout << endl;
    }
    return 0;
}