#include "validator.h"

const int MAX_N = 2e5;
const int MAX_Q = 2e5;
const int MAX_X = 1e9;

void run() {
    int maxn = Arg("maxn", MAX_N);
    int maxq = Arg("maxq", MAX_Q);
    int maxx = Arg("maxx", MAX_X);
    bool disjoint = Arg("disjoint", 0);
    bool permutation = Arg("permutation", 0);

    int n = Int(1, maxn);
    Space();
    int q = Int(1, maxq);
    Endl();

    vector<int> x = SpacedInts<int>(n, 1, maxx);
    if (permutation) {
        vector<int> sx = x;
        sort(sx.begin(), sx.end());
        for (int i = 0; i < n; i++) {
            if (sx[i] != i + 1) die_line("Array must be a permutation of 1..n");
        }
    }

    for (int i = 0; i < q; i++) {
        int a = Int(1, n);
        Space();
        int b = Int(1, n);
        Endl();
        if (disjoint && a + b > n) die_line("a + b must be <= n");
    }
}
