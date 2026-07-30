#include "validator.h"
#include <map>

const int MAX_N = 200000;
const int MAX_T = 100;

void run() {
    int t = Int(1, MAX_T);
    Endl();

    int maxn = Arg("maxn", MAX_N);
    int maxk_arg = Arg("maxk", MAX_N);
    bool at_most_one_odd = Arg("at_most_one_odd", 0);
    bool all_equal_count = Arg("all_equal_count", 0);

    long long total_n = 0;
    for (int tt = 0; tt < t; tt++) {
        int n = Int(1, maxn);
        Space();
        int k = Int(1, n);
        Endl();
        if (k > maxk_arg) die_line("k exceeds maxk constraint");

        total_n += n;
        if (total_n > MAX_N) die_line("Sum of n exceeds 2*10^5");

        map<int, int> cnt;
        for (int i = 0; i < n; i++) {
            int c = Int(1, k);
            cnt[c]++;
            if (i + 1 < n) Space();
        }
        Endl();

        if ((int)cnt.size() != k) die_line("Not every color from 1..k appears at least once");

        int odd_count = 0;
        int first_freq = -1;
        bool all_equal = true;
        for (auto& p : cnt) {
            if (p.second % 2 == 1) odd_count++;
            if (first_freq == -1) first_freq = p.second;
            else if (p.second != first_freq) all_equal = false;
        }
        if (at_most_one_odd && odd_count > 1)
            die_line("More than one color has an odd number of occurrences");
        if (all_equal_count && !all_equal)
            die_line("Not all colors appear the same number of times");
    }
}
