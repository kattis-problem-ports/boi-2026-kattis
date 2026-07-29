// Subtasks:
// 1: AC
// 2: AC
// 3: AC
// 4: AC
// _: WA
//
// x is descending, so the filler points start at x.back()+1 -- just above
// the *smallest* Pythagorean leg -- and walk upwards straight through the
// legs x[rem..] that were generated but not used.  Whenever the filler run
// is long enough to reach one, that filler lands on a leg and gains an extra
// integer distance to the anchor (0, N), so the answer has k+1 pairs.
// First broken at n=80, k=1486; 2743 of the 166750 valid inputs are wrong.

#include <iostream>
#include <vector>

using namespace std;

constexpr int N = 2*2*2 * 3*3 * 5 * 7;
constexpr int M = N*N;
const int K = 6e6;

int main() {
    int n, k;
    cin >> n >> k;

    if (n == 1) {
        cout << "0 0\n";
        return 0;
    }

    vector<int> x;
    for (int i = 1; (int) x.size()+1 < n; ++i) {
        if (M % i == 0) {
            int j = M / i;
            if (i % 2 == 0 && j % 2 == 0) {
                x.push_back((j-i)/2);
            }
        }
    }

    int rem = k;
    for (int i = 0; i < n; ++i) {
        if (rem > i) {
            rem -= i;
            continue;
        }

        cout << "0 " << N << '\n';
        for (int j = 0; j < rem; ++j)
            cout << x[j] << " 0\n";
        int w = x.back();
        for (int j = rem; j < i; ++j)
            cout << ++w << " 0\n";
        w = 0;
        int h = N;
        for (int j = i; j < n-1; ++j) {
            cout << ++w << ' ' << (h += K) << '\n';
        }
        break;
    }

    return 0;
}
