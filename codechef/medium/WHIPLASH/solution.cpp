
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while(t--) {
        long long n, s;
        cin >> n >> s;

        vector<long long> d(n), a(n);

        for(int i = 0; i < n; i++)
            cin >> d[i];

        for(int i = 0; i < n; i++)
            cin >> a[i];

        long long ans = 0;
        bool possible = true;

        for(int i = 0; i < n; i++) {
            if(a[i] > 3 * d[i]) {
                possible = false;
                break;
            }

            long long need = max(0LL, (a[i] - d[i] + 1) / 2);

            ans = max(ans, need);
        }

        if(!possible)
            cout << -1 << endl;
        else
            cout << s + 4 * ans << endl;
    }

    return 0;
}
