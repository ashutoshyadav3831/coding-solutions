#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct FenwickMax {
    int n;
    static constexpr long long NEG_INF = -(1LL << 60);
    vector<long long> bit;

    explicit FenwickMax(int size) : n(size), bit(size + 1, NEG_INF) {}

    // Update position idx (1-based) with val using max
    void update(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx) {
            if (val > bit[idx]) {
                bit[idx] = val;
            }
        }
    }

    // Query maximum on prefix [1..idx] (1-based)
    long long query(int idx) const {
        long long res = NEG_INF;
        for (; idx > 0; idx -= idx & -idx) {
            if (bit[idx] > res) {
                res = bit[idx];
            }
        }
        return res;
    }
};

long long solve_for_color(int n, const vector<long long>& a, const string& s, char target) {
    char other = (target == 'R') ? 'B' : 'R';
    vector<int> d(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        d[i + 1] = d[i] + (s[i] == other ? 1 : -1);
    }

    // Map d[x] in [-n, n] to [1 .. 2*n + 1]
    // Since we need prev_d >= d[i], map v -> (n + 1 - v) so larger v is a smaller index
    int offset = n + 1;
    int max_coord = 2 * n + 1;
    FenwickMax bit(max_coord);

    auto to_query_idx = [&](int v) { return offset - v; };
    auto to_update_idx = [&](int v) { return offset - v; };

    // Initial state before any kept target ball: boundary is d[0], sum is 0
    bit.update(to_update_idx(d[0]), 0);

    long long best = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] != target) continue;

        // We need prev_d >= d[i], which corresponds to query_idx <= to_query_idx(d[i])
        long long prev_best = bit.query(to_query_idx(d[i]));
        if (prev_best <= FenwickMax::NEG_INF / 2) continue;

        long long cur_sum = prev_best + a[i];
        int next_d = d[i + 1];

        // Check if suffix [i + 1, n) is valid: d[n] <= next_d
        if (d[n] <= next_d && cur_sum > best) {
            best = cur_sum;
        }

        bit.update(to_update_idx(next_d), cur_sum);
    }

    return best;
}

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    string s;
    cin >> s;

    long long ans_r = solve_for_color(n, a, s, 'R');
    long long ans_b = solve_for_color(n, a, s, 'B');
    cout << max(0LL, max(ans_r, ans_b)) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}