#include "validator.h"

void run() {
    int maxn = Arg("maxn", 500);
    int minn = Arg("minn", 4);
    int expected_subtask = Arg("subtask", -1);

    int seed = Int(0, 2000000000);
    Space();
    int n = Int(minn, maxn);
    Space();
    int t = Int(1, 200);
    Space();
    int subtask = Int(0, 4);
    Space();
    string mode = Word();
    if (mode != "rnd" && mode != "fixed") {
        die_line("mode must be \"rnd\" or \"fixed\"");
    }

    if (n < 4) die_line("n must be at least 4");
    if (expected_subtask != -1 && subtask != expected_subtask) {
        die_line("subtask field in input does not match expected subtask");
    }
    if (subtask >= 1 && t != 200) {
        die_line("secret tests must have t=200");
    }
    if (subtask >= 1 && mode != "rnd") {
        die_line("secret tests must use rnd mode");
    }

    if (mode == "fixed") {
        for (int rep = 0; rep < t; rep++) {
            vector<int> perm(n);
            for (int i = 0; i < n; i++) {
                Space();
                perm[i] = Int(1, n);
            }
            AssertUnique(perm);
        }
    }
    Endl();
}
