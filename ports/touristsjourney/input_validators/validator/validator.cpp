#include "validator.h"

const int MAX_N = 200000;
const int MAX_K = 10000;

void run() {
    int maxn = Arg("maxn", MAX_N);
    int maxk = Arg("maxk", MAX_K);
    bool tree = Arg("tree", 0);
    bool unicyclic = Arg("unicyclic", 0);

    int n = Int(2, maxn);
    Space();
    int m = Int(n - 1, n + 10);
    Space();
    int k = Int(1, maxk);
    Endl();

    if (tree && m != n - 1) die_line("m must equal n-1 (tree)");
    if (unicyclic && !(m == n - 1 || m == n)) die_line("m must equal n-1 or n");

    vector<vector<int>> adj(n + 1);
    set<pair<int, int>> edges;
    for (int i = 0; i < m; i++) {
        int u = Int(1, n);
        Space();
        int v = Int(1, n);
        Endl();
        if (u == v) die_line("Self-loop");
        int a = min(u, v), b = max(u, v);
        if (edges.count({a, b})) die_line("Duplicate edge");
        edges.insert({a, b});
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> seen(n + 1, 0);
    seen[1] = 1;
    vector<int> q{1};
    for (size_t qi = 0; qi < q.size(); qi++) {
        int x = q[qi];
        for (int y : adj[x]) if (!seen[y]) {
            seen[y] = 1;
            q.push_back(y);
        }
    }
    if ((int)q.size() != n) die_line("Graph is not connected");
}
