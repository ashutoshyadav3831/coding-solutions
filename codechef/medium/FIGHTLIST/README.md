# FIGHTLIST

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Final Wishlist

There are $N$ fighters standing in a row. The fighter at position $i$ has strength $P_i$. No two fighters have the same strength.

In each round, you must choose two adjacent fighters to fight. The weaker fighter is eliminated, and the stronger one stays in the row with unchanged strength; the remaining fighters close the gap, keeping their relative order. The tournament ends when only one fighter remains, so the fighter with strength $N$ is always the champion.

The champion has a wishlist of fighters they want to defeat personally, given as a binary array $B$ of length $N$: the fighter initially at position $i$ is on the wishlist if and only if $B_i = 1$.

Find the minimum number of fights the champion must take part in to personally defeat every fighter on the wishlist.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of three lines of input.
- The first line of each test case contains a single integer $N$ — the number of fighters.
- The second line contains $N$ space-separated integers $P_1, P_2, \ldots, P_N$ — the strengths of the fighters.
- The third line contains $N$ space-separated integers $B_1, B_2, \ldots, B_N$ — the champion's wishlist.
### Output Format

For each test case, output on a new line the minimum number of fights the champion must take part in.

### Constraints
- $1 \leq T \leq 10^5$
- $1 \leq N \leq 2 \cdot 10^5$
- $P$ is a permutation of the integers from $1$ to $N$.
- $B_i \in \{0,1\}$
- If $P_i=N$, then $B_i=0$.
- The sum of $N$ over all test cases does not exceed $2 \cdot 10^5$.
### Sample 1:
Input
Output
```
3
5
2 1 5 3 4
1 1 0 1 0
5
1 4 2 5 3
0 1 0 0 1
6
6 1 4 2 5 3
0 0 0 1 0 1

```
```
4
2
4

```
### Explanation:

 **Test case 1:** The champion must defeat the fighters with strengths $1$, $2$ and $3$, and it can be shown that the champion takes part in all four fights.

 **Test case 2:** The fighter with strength $4$ defeats the fighters with strengths $1$ and $2$. The champion then defeats the fighters with strengths $4$ and $3$, fulfilling the wishlist in two fights.

## Solution

**Language:** C++  
**Runtime:** 0.02 s  
**Memory:** N/A  
**Submitted:** 2026-12-16T14:56:48.330Z  

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int solve_side(const vector<int>& vals, const vector<int>& wish) {
    int m = vals.size();
    if (m == 0) return 0;

    int fights = 0;
    int last_wish_val = 0; // 0 means abhi tak koi wishlist fighter nahi mila
    int cur_max = 0;
    bool has_wish = false;

    for (int i = 0; i < m; i++) {
        if (wish[i] == 1) {
            fights++; // Wishlist fighter ko champion khud harayega

            if (!has_wish) {
                // First block (Champion aur pehle wishlist fighter ke beech)
                if (cur_max > vals[i]) {
                    fights++;
                }
            } else {
                // Middle block (last_wish_val aur vals[i] ke beech)
                // Dono wishlist fighters se bada hone par hi M bachega
                if (cur_max > max(last_wish_val, vals[i])) {
                    fights++;
                }
            }

            has_wish = true;
            last_wish_val = vals[i];
            cur_max = 0;
        } else {
            cur_max = max(cur_max, vals[i]);
        }
    }

    // Tail block (aakhiri wishlist fighter ke baad)
    if (cur_max > 0) {
        if (!has_wish) {
            fights = 1;
        } else if (cur_max > last_wish_val) {
            fights++;
        }
    }

    return fights;
}

void solve() {
    int n;
    cin >> n;
    vector<int> p(n), b(n);
    int champ_pos = 0;

    for (int i = 0; i < n; i++) {
        cin >> p[i];
        if (p[i] == n) champ_pos = i;
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    vector<int> left_vals, left_wish;
    for (int i = champ_pos - 1; i >= 0; i--) {
        left_vals.push_back(p[i]);
        left_wish.push_back(b[i]);
    }

    vector<int> right_vals, right_wish;
    for (int i = champ_pos + 1; i < n; i++) {
        right_vals.push_back(p[i]);
        right_wish.push_back(b[i]);
    }

    cout << solve_side(left_vals, left_wish) + solve_side(right_vals, right_wish) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

---

[View on CodeChef](https://www.codechef.com/problems/FIGHTLIST)