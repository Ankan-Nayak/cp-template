#include <bits/stdc++.h>
using namespace std;

void dfs(int node, vector<vector<int>>& adj, vector<int>& vis, stack<int>& st) {
    vis[node] = 1;
    for (int nxt : adj[node]) {
        if (!vis[nxt]) {
            dfs(nxt, adj, vis, st);
        }
    }
    st.push(node); // push after all descendants are processed
}

vector<int> topoSortDFS(int V, vector<vector<int>>& adj) {
    vector<int> vis(V, 0);
    stack<int> st;

    for (int i = 0; i < V; i++) {
        if (!vis[i]) {
            dfs(i, adj, vis, st);
        }
    }

    vector<int> ans;
    while (!st.empty()) {
        ans.push_back(st.top());
        st.pop();
    }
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

    vector<int> res = topoSortDFS(V, adj);
    for (int x : res) cout << x << " ";
    cout << endl;
    return 0;
}






#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> g;
vector<int> vis;
int n, m;
vector<int> topo;

void dfs_topo(int node)
{
    vis[node] = 1;
    for (auto v : g[node])
    {
        if (!vis[v])
        {
            dfs_topo(v);
        }
    }
    topo.push_back(node);
}

int dp[100000]; // longest path starting at node
int rec(int node) {
    if (dp[node] != -1) return dp[node];
    int ans = 1;
    for (auto child : g[node]) {
        ans = max(ans, 1 + rec(child));
    }
    return dp[node] = ans;
}


int main()
{
    cin >> n >> m;
    g.resize(n + 1);
    vis.assign(n + 1, 0);

    for (int i = 0; i < m; i++)
    {
        int l, r;
        cin >> l >> r;
        g[l].push_back(r);
    }

    for (int i = 1; i <= n; i++)
    {
        if (!vis[i])
        {
            dfs_topo(i);
        }
    }
    reverse(topo.begin(), topo.end());

    for (int i = 0; i < topo.size(); i++)
    {
        cout << topo[i] << " ";
    }


    // recursive
    memset(dp, -1, sizeof(dp));
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans = max(ans, rec(i));
    }
    cout << ans << '\n';


    // iterative
    for (auto node : topo) {
        for (auto child : g[node]) {
            dp[child] = max(dp[child], 1 + dp[node]);
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans = max(ans, dp[i]);
    }
    // node count, edge count = ans - 1
}