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