#include "validator.h"

const int MAX_N = 100;

void run() {
    int maxn = Arg("maxn", MAX_N);
    bool k_max = Arg("k_max", 0);
    bool k_zero = Arg("k_zero", 0);
    bool k_le_n = Arg("k_le_n", 0);
    bool k_le_n2_8 = Arg("k_le_n2_8", 0);

    int n = Int(1, maxn);
    Space();
    long long k = Int(0LL, (long long)n * (n - 1) / 2);
    Endl();

    if (k_max && k != (long long)n * (n - 1) / 2)
        die_line("k_max set but k != n*(n-1)/2");
    if (k_zero && k != 0)
        die_line("k_zero set but k != 0");
    if (k_le_n && k > n)
        die_line("k_le_n set but k > n");
    if (k_le_n2_8 && k > (long long)n * (n - 1) / 8)
        die_line("k_le_n2_8 set but k > n*(n-1)/8");
}
