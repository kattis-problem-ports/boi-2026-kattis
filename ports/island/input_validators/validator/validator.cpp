#include "validator.h"
#include <queue>

const int MAX_N = 1000;
const int MAX_Q = 100000;

void run() {
    int max_n = Arg("max_n", MAX_N);
    int max_q = Arg("max_q", MAX_Q);
    bool contiguous_rows = Arg("contiguous_rows", 0);
    bool contiguous_cols = Arg("contiguous_cols", 0);
    bool no_2x2_land = Arg("no_2x2_land", 0);

    int n = Int(3, max_n);
    Space();
    int q = Int(1, max_q);
    Endl();

    vector<string> g(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char c = Char();
            if (c != '.' && c != '#') die_line(string("Invalid grid character: ") + c);
            g[i] += c;
        }
        Endl();
    }

    // First and last rows must be all water
    for (int j = 0; j < n; j++) {
        if (g[0][j] != '.') die_line("First row must contain only water cells");
        if (g[n - 1][j] != '.') die_line("Last row must contain only water cells");
    }
    // First and last columns must be all water
    for (int i = 0; i < n; i++) {
        if (g[i][0] != '.') die_line("First column must contain only water cells");
        if (g[i][n - 1] != '.') die_line("Last column must contain only water cells");
    }

    // Land cells form one connected component, water cells form one connected component
    auto count_component = [&](char target) -> int {
        vector<vector<bool>> vis(n, vector<bool>(n, false));
        int start_r = -1, start_c = -1;
        for (int i = 0; i < n && start_r == -1; i++)
            for (int j = 0; j < n && start_r == -1; j++)
                if (g[i][j] == target) { start_r = i; start_c = j; }
        if (start_r == -1) return 0;
        queue<pair<int,int>> qb;
        qb.push({start_r, start_c});
        vis[start_r][start_c] = true;
        int cnt = 0;
        int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
        while (!qb.empty()) {
            auto [r, c] = qb.front(); qb.pop();
            cnt++;
            for (int d = 0; d < 4; d++) {
                int nr = r + dx[d], nc = c + dy[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                if (vis[nr][nc] || g[nr][nc] != target) continue;
                vis[nr][nc] = true;
                qb.push({nr, nc});
            }
        }
        int total = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (g[i][j] == target) total++;
        if (cnt != total) die_line(string("Cells of type ") + target + " are not connected");
        return cnt;
    };

    int land_cnt = count_component('#');
    if (land_cnt == 0) die_line("There must be at least one land cell");
    count_component('.');

    // Subtask 2/4 check: no row has water between land
    if (contiguous_rows) {
        for (int i = 0; i < n; i++) {
            int state = 0;
            for (int j = 0; j < n; j++) {
                int is_land = (g[i][j] == '#') ? 1 : 0;
                if ((state % 2) != is_land) state++;
            }
            if (state >= 3) die_line("Subtask constraint violated: a row has water cells between land cells");
        }
    }
    // Subtask 2 check: no column has water between land
    if (contiguous_cols) {
        for (int j = 0; j < n; j++) {
            int state = 0;
            for (int i = 0; i < n; i++) {
                int is_land = (g[i][j] == '#') ? 1 : 0;
                if ((state % 2) != is_land) state++;
            }
            if (state >= 3) die_line("Subtask constraint violated: a column has water cells between land cells");
        }
    }
    // Subtask 3 check: no 2x2 land
    if (no_2x2_land) {
        for (int i = 0; i + 1 < n; i++)
            for (int j = 0; j + 1 < n; j++)
                if (g[i][j] == '#' && g[i+1][j] == '#' && g[i][j+1] == '#' && g[i+1][j+1] == '#')
                    die_line("Subtask constraint violated: a 2x2 square has only land cells");
    }

    for (int k = 0; k < q; k++) {
        int r1 = Int(2, n - 1);
        Space();
        int c1 = Int(2, n - 1);
        Space();
        int r2 = Int(2, n - 1);
        Space();
        int c2 = Int(2, n - 1);
        Endl();
        if (g[r1 - 1][c1 - 1] != '#') die_line("Query first cell is not land");
        if (g[r2 - 1][c2 - 1] != '#') die_line("Query second cell is not land");
    }
}
