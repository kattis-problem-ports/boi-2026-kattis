// Subtasks:
// 1: AC
// 2: AC
// 3: AC
// _: WA
//
// Probe for the most natural way to get this construction wrong, kept for
// provenance: the same "anchor at (0,N) + collinear run + junk far away"
// shape as the model solution, but the filler points on the x-axis simply
// continue past the last Pythagorean leg that was consumed.  The legs are
// taken smallest-first, so the fillers walk straight into the next legs and
// each collision adds an unwanted integer distance to the anchor.
//
// This is exactly the class of bug that data/killer.py targets: it is wrong
// on 8544 of the 166750 valid inputs, all with n >= 54, and nothing about
// it is visible on small n, on k = 0, or on k = n(n-1)/2.

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

const ll N = 2520;          // 2^3 * 3^2 * 5 * 7, lots of Pythagorean legs
const ll JUNK_STEP = 6000000;

int main() {
    int n; ll k;
    cin >> n >> k;

    if (n == 1) { cout << "0 0\n"; return 0; }

    // every w > 0 with w^2 + N^2 a perfect square, ascending
    vector<ll> legs;
    for (ll a = 1; a * a <= N * N / 4; a++)
        if ((N * N / 4) % a == 0 && N * N / 4 / a - a > 0)
            legs.push_back(N * N / 4 / a - a);
    sort(legs.begin(), legs.end());

    // k = C(i,2) + rem with 0 <= rem <= i
    int i = 0; ll rem = k;
    for (i = 0; i < n; i++) { if (rem > i) rem -= i; else break; }

    vector<pair<ll, ll>> ans;
    ans.push_back({0, N});
    for (ll j = 0; j < rem; j++) ans.push_back({legs[j], 0});

    ll w = rem ? legs[rem - 1] : 0;          // <-- the bug: no leg check here
    for (ll j = rem; j < i; j++) ans.push_back({++w, 0});

    for (ll j = 1; j <= n - 1 - i; j++) ans.push_back({j, N + j * JUNK_STEP});

    for (auto& p : ans) cout << p.first << " " << p.second << "\n";
}
