// AC, minimum score (1 point in group 4)

// Time-limit calibration submission.
//
// This is roope_circle.cpp (the model solution) with one change: after it has
// found the Hamiltonian cycle, but before printing the answer, it pads the test
// case with extra queries up to the largest number of queries that still earns
// points for the group. It therefore produces the maximum query volume (and
// hence the maximum judge<->contestant I/O) that any scoring submission can,
// which is what the time limit needs to accommodate.
//
// The padding queries are uniformly random *distinct* pairs routed through the
// same memoization table the solver uses, so each one costs a map insertion and
// lookup just like a genuine query would. The intent is that a reasonable
// solution running right at the query limit is not slower than this one.
//
// The pad target is derived from n, since that identifies the group:
//   n = 4   -> group 1,     Q <= 12
//   n = 50  -> groups 2, 3, Q <= 300   (tightest of the two)
//   n = 500 -> group 4,     Q <= 1500  (scores exactly 1 point)
// Padding to a flat 1500 everywhere would zero out groups 1-3, so the small
// groups are padded to their own limits instead; they are tiny and contribute
// almost nothing to the runtime anyway.

#include <iostream>
#include <vector>
#include <map>
#include <random>
#include <algorithm>
#include <cassert>

using namespace std;
using ll = long long;

#define all(x) x.begin(), x.end()
#define sz(x) (int)(x).size()
// mt19937 mt(time(0));
mt19937 mt(1337);

map<pair<ll, ll>, bool> mem;
ll queries_made = 0;  // real queries printed in the current test case

// Largest Q that still scores for the group this n belongs to.
ll pad_target(ll n) {
    if (n <= 4) return 12;      // group 1
    if (n <= 50) return 300;    // groups 2 and 3
    return 1500;                // group 4
}

bool ask(ll u, ll v) {
    if (u > v) return !ask(v, u);
    if (mem.count({u, v})) return mem[{u, v}];
    queries_made++;
    cout << "? " << u+1 << " " << v+1 << endl;
    char r;
    cin >> r;
    return mem[{u, v}] = r == '>';
}

// A query that ignores the memo table, used only when n is too small for the
// budget to be filled with distinct pairs.
void repeat_ask(ll u, ll v) {
    queries_made++;
    cout << "? " << u+1 << " " << v+1 << endl;
    char r;
    cin >> r;
}

// Burn the remaining query budget on uniformly random distinct pairs, so the
// group average lands exactly on the limit.
void pad(ll n) {
    ll target = pad_target(n);
    // With target <= n*(n-1)/2 pairs available and only queries_made < target of
    // them used, a fresh pair always exists and rejection sampling terminates.
    // Group 1 is the exception: n = 4 has 6 pairs but a budget of 12, so there
    // we have to allow repeats.
    bool distinct_possible = 2 * target <= n * (n - 1);
    while (queries_made < target) {
        ll u = mt() % n, v = mt() % n;
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (!mem.count({u, v})) ask(u, v);
        else if (!distinct_possible) repeat_ask(u, v);
    }
}

void solve(ll n) {
    mem.clear();
    queries_made = 0;

    // initialize length 2 paths
    vector<vector<ll>> paths;
    for (ll i = 0; i < n/2; i++) {
        if (ask(2*i, 2*i+1)) paths.push_back({2*i, 2*i+1});
        else paths.push_back({2*i+1, 2*i});
    }
    if (n & 1) paths.push_back({n-1});

    auto split_random_path = [&]() {
        int msz = 0;
        for (int i = 0; i < sz(paths); ++i) msz = max(msz, sz(paths[i]));
        if (msz <= 1) return;
        ll i;
        do i = mt() % sz(paths);
        while (sz(paths[i]) < 2);
        ll k = 1 + mt() % (sz(paths[i]) - 1);
        paths.emplace_back(paths[i].begin() + k, paths[i].end());
        paths[i].erase(paths[i].begin() + k, paths[i].end());
    };

    ll bad_iterations = 0, good_it = 0;
    bool strategy = 1;
    vector<vector<ll>> rejected[2];
    auto stop_strategy = [&] () {
        strategy = 0;
        paths.insert(paths.end(), all(rejected[0]));
        paths.insert(paths.end(), all(rejected[1]));
        rejected[0].clear();
        rejected[1].clear();
    };
    merge_paths:
    ll a = 0, b = 0;
    while (sz(paths) + sz(rejected[0]) + sz(rejected[1]) > 1) {
        auto &rej = rejected[(good_it+1) % 2];
        if (strategy && sz(rej)) {
            if (ask(paths[a].back(), rej.back().front())) {
                paths[a].insert(paths[a].end(), all(rej.back()));
                rej.pop_back();
                good_it++;
                paths.insert(paths.end(), all(rejected[good_it % 2]));
                rejected[good_it % 2].clear();
            } else {
                paths.push_back(std::move(rej.back()));
                rej.pop_back();
                bad_iterations++;
            }
            continue;
        } else if (strategy && sz(paths) == 1) stop_strategy();
        if (!strategy) {
            a = mt() % sz(paths);
        }
        b = mt() % sz(paths);
        if (a == b) continue;
        if (ask(paths[a].back(), paths[b].front())) {
            paths[a].insert(paths[a].end(), all(paths[b]));
            paths.erase(paths.begin() + b);
            good_it++;
            paths.insert(paths.end(), all(rejected[good_it % 2]));
            rejected[good_it % 2].clear();
        } else if (++bad_iterations % (max(n, 10ll)) == 0) {
            stop_strategy();
            split_random_path();
        } else if (strategy) {
            swap(paths[b], paths.back());
            rejected[good_it % 2].push_back(paths.back());
            paths.pop_back();
        }
    }
    if (!ask(paths[0].back(), paths[0][0])) {
        stop_strategy();
        split_random_path();
        split_random_path();
        goto merge_paths;
    }

    // verify correctness
    for (ll i = 0; i+1 < n; i++) {
        assert(ask(paths[0][i], paths[0][i+1]));
    }
    assert(ask(paths[0].back(), paths[0][0]));

    pad(n);

    cout << "! ";
    for (ll i = 0; i < n; i++) {
        cout << paths[0][i]+1 << " ";
    }
    cout << endl;
}
int main() {
    int n, t;
    cin >> n >> t;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i != j && (j > i) != (abs(j-i) <= n/2)) cout << 1;
            else cout << 0;
        }
        cout << endl;
    }

    for (int ti = 0; ti < t; ++ti) solve(n);
}
