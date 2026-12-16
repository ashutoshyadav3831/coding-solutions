
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while(t--) {
        int n;
        long long k;
        cin >> n >> k;

        vector<long long> p(n), a(n);
        
        for(int i = 0; i < n; i++) {
            cin >> p[i];
        }

        bool possible = true;

        for(int i = 0; i < n; i++) {
            int prev = (i - 1 + n) % n;

            a[i] = k - p[i] + p[prev];

            if(a[i] < 1)
                possible = false;
        }

        if(!possible) {
            cout << -1 << endl;
        }
        else {
            for(int i = 0; i < n; i++) {
                cout << a[i] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}
