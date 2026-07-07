#include "validate.h"

#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <signal.h>
using namespace std;

typedef long long ll;

static const long MAX_QUERIES = 10000;

static mt19937 r_dev;

template<typename T>
static void shuffle_vec(T& arr) {
    shuffle(arr.begin(), arr.end(), r_dev);
}

int main(int argc, char** argv) {
    init_io(argc, argv);

    // Avoid being killed when contestant closes their pipe
    signal(SIGPIPE, SIG_IGN);

    int seed, n, t, subtask;
    string mode;
    if (!(judge_in >> seed >> n >> t >> subtask >> mode)) {
        judge_error("Malformed judge input header");
    }
    if (subtask < 0 || subtask > 4) {
        judge_error("Invalid subtask in judge input");
    }

    r_dev.seed((unsigned)seed ^ 0xE28015A6u);

    vector<vector<int>> perms;
    if (mode == "fixed") {
        perms.assign(t, vector<int>(n));
        for (int rep = 0; rep < t; rep++) {
            vector<int> seen(n+1, 0);
            for (int i = 0; i < n; i++) {
                int x;
                if (!(judge_in >> x) || x < 1 || x > n || seen[x]) {
                    judge_error("Malformed fixed permutation in judge input");
                }
                seen[x] = 1;
                perms[rep][x-1] = i+1;
            }
        }
    } else if (mode != "rnd") {
        judge_error("Unknown mode in judge input: %s", mode.c_str());
    }

    // Send n and t to the contestant
    cout << n << " " << t << "\n" << flush;

    // Read the n x n tournament graph from the contestant
    vector<vector<unsigned char>> G(n+1, vector<unsigned char>(n+1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            char c;
            if (!(cin >> c)) {
                wrong_answer("EOF while reading graph at row %d col %d", i, j);
            }
            if (c == '0') G[i][j] = 0;
            else if (c == '1') G[i][j] = 1;
            else {
                wrong_answer("Invalid character in graph description at row %d col %d", i, j);
            }
            if (i == j && G[i][j]) {
                wrong_answer("Self-loop in graph at node %d", i);
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i+1; j <= n; j++) {
            if (G[i][j] == G[j][i]) {
                wrong_answer("Not a valid tournament: edge between nodes %d and %d is missing or duplicated", i, j);
            }
        }
    }

    long total_queries = 0;

    for (int rep = 0; rep < t; rep++) {
        vector<int> perm;
        if (mode == "rnd") {
            perm.resize(n);
            for (int i = 0; i < n; i++) perm[i] = i+1;
            shuffle_vec(perm);
        } else {
            perm = perms[rep];
        }

        long query_count = 0;
        while (true) {
            char op;
            if (!(cin >> op)) {
                wrong_answer("Unexpected EOF during test case %d", rep+1);
            }
            if (op == '?') {
                query_count++;
                if (query_count > MAX_QUERIES) {
                    wrong_answer("Too many queries in test case %d", rep+1);
                }
                int u, v;
                if (!(cin >> u >> v)) {
                    wrong_answer("Failed to read query operands in test case %d", rep+1);
                }
                if (u < 1 || u > n || v < 1 || v > n || u == v) {
                    wrong_answer("Invalid query operands in test case %d", rep+1);
                }
                int ou = perm[u-1], ov = perm[v-1];
                if (G[ou][ov]) cout << '>' << "\n";
                else cout << '<' << "\n";
                cout << flush;
            } else if (op == '!') {
                vector<int> cycle(n);
                vector<int> seen(n+1, 0);
                for (int i = 0; i < n; i++) {
                    if (!(cin >> cycle[i])) {
                        wrong_answer("Failed to read cycle in test case %d", rep+1);
                    }
                    if (cycle[i] < 1 || cycle[i] > n) {
                        wrong_answer("Cycle node out of range in test case %d", rep+1);
                    }
                    if (seen[cycle[i]]) {
                        wrong_answer("Duplicate node in cycle of test case %d", rep+1);
                    }
                    seen[cycle[i]] = 1;
                }
                for (int i = 0; i < n; i++) {
                    int a = cycle[i], b = cycle[(i+1) % n];
                    int oa = perm[a-1], ob = perm[b-1];
                    if (!G[oa][ob]) {
                        wrong_answer("Cycle uses non-existent edge in test case %d", rep+1);
                    }
                }
                total_queries += query_count;
                break;
            } else {
                wrong_answer("Unexpected token from contestant in test case %d", rep+1);
            }
        }
    }

    // Optional: drain trailing input, but don't fail on it (process may have already exited)
    double Q = (double)total_queries / (double)t;

    double score = 0.0;
    double subtask_max = 1.0;
    if (subtask == 0) {
        // Sample mode: just verify correctness
        judge_message("sample Q=%.2f", Q);
        accept_with_score(0.0);
    } else if (subtask == 1) {
        if (n != 4) judge_error("Subtask 1 expects n=4 but got n=%d", n);
        score = (Q <= 12.0) ? 1.0 : 0.0;
        subtask_max = 1.0;
    } else if (subtask == 2) {
        if (n != 50) judge_error("Subtask 2 expects n=50 but got n=%d", n);
        score = (Q <= 1225.0) ? 2.0 : 0.0;
        subtask_max = 2.0;
    } else if (subtask == 3) {
        if (n != 50) judge_error("Subtask 3 expects n=50 but got n=%d", n);
        score = (Q <= 300.0) ? 3.0 : 0.0;
        subtask_max = 3.0;
    } else { // subtask == 4
        if (n != 500) judge_error("Subtask 4 expects n=500 but got n=%d", n);
        if (Q <= 1500.0) {
            double points = floor(25000.0 / (max(750.0, Q) - 500.0) - 24.0);
            if (points < 0) points = 0;
            if (points > 76) points = 76;
            score = points;
        } else {
            score = 0.0;
        }
        subtask_max = 76.0;
    }

    judge_message("subtask=%d Q=%.2f score=%.4f / %.0f", subtask, Q, score, subtask_max);
    accept_with_score(score);
}
