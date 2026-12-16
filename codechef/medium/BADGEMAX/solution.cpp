#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> freq(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x >= 1 && x <= n) {
            freq[x]++;
        }
    }

    int lone = 0;
    for (int v = 1; v <= n; ++v) {
        if (freq[v] == 1) {
            lone++;
        }
    }

    cout << min(n, n - lone + 2) << '\n';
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