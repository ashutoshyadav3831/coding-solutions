# BALLELIM

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Ball Elimination

There are $N$ balls in a row. Each ball is colored either red or blue, and the $i$-th ball from the left has the integer $A_i$ written on it. The colors are given by a string $S$ of length $N$: $S_i$ is `R` if the $i$-th ball is red, and `B` if it is blue.

In one operation, you can choose two **adjacent** balls of **different** colors and remove both of them. The remaining balls then close the gap, keeping their order.

You must keep performing operations until no operation is possible.

Find the maximum possible sum of the numbers written on the balls that remain at the end. If no balls remain, this sum is $0$.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of three lines of input.
- The first line of each test case contains a single integer $N$ — the number of balls.
- The second line contains $N$ space-separated integers $A_1, A_2, \ldots, A_N$ — the numbers written on the balls.
- The third line contains a string $S$ of length $N$ — the colors of the balls.
### Output Format

For each test case, output on a new line the maximum possible sum of the numbers written on the remaining balls.

### Constraints
- $1 \leq T \leq 3 \cdot 10^4$
- $2 \leq N \leq 2 \cdot 10^5$
- $1 \leq A_i \leq 10^9$
- $S$ consists only of the characters `R` and `B`.
- The sum of $N$ over all test cases does not exceed $2 \cdot 10^5$.
### Sample 1:
Input
Output
```
4
5
3 8 2 6 4
RBRRB
4
7 1 9 2
RBBR
6
5 1 7 3 2 9
BRBBRB
5
1000000000 1000000000 1 1000000000 1000000000
RRBRR

```
```
3
0
16
3000000000

```
### Explanation:

 **Test case 1:** Remove balls $2$ and $3$, leaving the colors `RRB` with numbers $[3, 6, 4]$. Then remove the last two balls. Only the ball with $3$ remains. It can be shown that no larger sum is possible.

 **Test case 2:** For example, remove balls $1$ and $2$, and then the remaining two balls. No balls remain, and it can be shown that this always happens.

 **Test case 3:** Remove balls $1$ and $2$, leaving `BBRB` with numbers $[7, 3, 2, 9]$. Then remove the second and third balls. The balls with $7$ and $9$ remain, for a sum of $16$.

 **Test case 4:** Remove balls $2$ and $3$. The three remaining balls are all red, and their sum is $3000000000$.

## Solution

**Language:** C++  
**Runtime:** 0.03 s  
**Memory:** N/A  
**Submitted:** 2026-12-16T14:50:53.857Z  

```cpp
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
```

---

[View on CodeChef](https://www.codechef.com/problems/BALLELIM)