
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while(t--) {
        int n, ans = 0;
        cin >> n;

        vector<int> a(n);
        set<int> s;

        for(int i = 0; i < n; i++) {
            cin >> a[i];

            if(i > 0 && a[i] != a[i-1] && s.count(a[i])) {
                ans++;
            }

            s.insert(a[i]);
        }

        cout << ans << endl;
    }

    return 0;
}
