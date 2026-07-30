#include "validate.h"

#include <vector>
#include <string>
#include <map>
#include <cctype>
using namespace std;

typedef long long ll;

int main(int argc, char **argv) {
    init_io(argc, argv);

    int t;
    judge_in >> t;

    vector<int> ns(t), ks(t);
    vector<vector<int>> input_colors(t);
    for (int tt = 0; tt < t; tt++) {
        judge_in >> ns[tt] >> ks[tt];
        input_colors[tt].resize(ns[tt]);
        for (int i = 0; i < ns[tt]; i++) judge_in >> input_colors[tt][i];
    }

    auto check = [&](istream& sol, feedback_function feedback) -> int {
        // Returns number of test cases solved with YES (0 if any failure)
        int yes_count = 0;
        for (int tt = 0; tt < t; tt++) {
            int n = ns[tt], k = ks[tt];
            string verdict;
            if (!(sol >> verdict)) {
                feedback("Missing verdict for test case %d", tt + 1);
            }
            for (char& c : verdict) c = toupper((unsigned char)c);
            if (verdict != "YES" && verdict != "NO") {
                feedback("Invalid verdict for test case %d (must be YES or NO)", tt + 1);
            }
            if (verdict == "NO") {
                continue;
            }
            // YES: read n integers, verify they form a permutation of input multiset and that each color is balanced
            vector<int> out(n);
            for (int i = 0; i < n; i++) {
                if (!(sol >> out[i])) {
                    feedback("Missing output value at position %d of test case %d", i + 1, tt + 1);
                }
                if (out[i] < 1 || out[i] > k) {
                    feedback("Output value out of range [1, k] in test case %d", tt + 1);
                }
            }
            map<int, int> in_cnt, out_cnt;
            map<int, ll> out_sum;
            for (int c : input_colors[tt]) in_cnt[c]++;
            for (int i = 0; i < n; i++) {
                out_cnt[out[i]]++;
                out_sum[out[i]] += (ll)(i + 1);
            }
            if (in_cnt != out_cnt) {
                feedback("Output multiset of colors does not match input in test case %d", tt + 1);
            }
            // Each color is balanced: average position = (n+1)/2
            // i.e., 2 * sum = cnt * (n+1)
            for (auto& p : out_cnt) {
                int color = p.first;
                int c = p.second;
                ll s = out_sum[color];
                if (2 * s != (ll)c * (n + 1)) {
                    feedback("Color is not balanced in test case %d", tt + 1);
                }
            }
            yes_count++;
        }
        string trailing;
        if (sol >> trailing) {
            feedback("Trailing output after all test cases");
        }
        return yes_count;
    };

    int judge_yes = check(judge_ans, judge_error);
    int contestant_yes = check(author_out, wrong_answer);

    if (contestant_yes < judge_yes) {
        wrong_answer("Contestant reported NO on a test case where a valid arrangement exists");
    }
    if (contestant_yes > judge_yes) {
        judge_error("Contestant found YES where judge said NO");
    }

    accept();
}
