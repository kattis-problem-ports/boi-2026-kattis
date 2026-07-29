#include "validate.h"

#include <vector>
#include <set>
#include <utility>
using namespace std;

using ll = long long;
using lll = __int128;

const ll COORD_LIMIT = 1e9;

static bool is_perfect_square(ll d2) {
    if (d2 < 0) return false;
    ll lo = 0, hi = 3e9;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        lll m2 = (lll)mid * mid;
        if (m2 <= (lll)d2) lo = mid;
        else hi = mid - 1;
    }
    return (lll)lo * lo == (lll)d2;
}

int main(int argc, char **argv) {
    init_io(argc, argv);

    int n;
    ll k;
    judge_in >> n >> k;

    auto check = [&](istream& sol, feedback_function feedback) {
        vector<pair<ll, ll>> pts(n);
        for (int i = 0; i < n; i++) {
            if (!(sol >> pts[i].first >> pts[i].second)) {
                feedback("Could not read point %d", i + 1);
            }
            if (pts[i].first < -COORD_LIMIT || pts[i].first > COORD_LIMIT ||
                pts[i].second < -COORD_LIMIT || pts[i].second > COORD_LIMIT) {
                feedback("Coordinate out of range at point %d", i + 1);
            }
        }

        string trailing;
        if (sol >> trailing) {
            feedback("Trailing output after %d points", n);
        }

        set<pair<ll, ll>> seen;
        for (int i = 0; i < n; i++) {
            if (seen.count(pts[i])) {
                feedback("Duplicate point at index %d", i + 1);
            }
            seen.insert(pts[i]);
        }
        ll integer_pairs = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                ll dx = pts[i].first - pts[j].first;
                ll dy = pts[i].second - pts[j].second;
                ll d2 = dx * dx + dy * dy;
                if (is_perfect_square(d2)) integer_pairs++;
            }
        }
        if (integer_pairs != k) {
            feedback("Expected %lld integer-distance pairs, got %lld", k, integer_pairs);
        }
    };

    check(judge_ans, judge_error);
    check(author_out, wrong_answer);

    accept();
}
