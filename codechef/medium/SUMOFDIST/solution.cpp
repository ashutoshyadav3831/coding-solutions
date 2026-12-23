
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        long long a, b, d;
        cin >> a >> b >> d;
        long long l = abs(a - b);
        if (d < l)
            cout << 0 << endl;
        else if (d == l)
            cout << l + 1 << endl;
        else if ((d - l) % 2 == 0)
            cout << 2 << endl;
        else
            cout << 0 << endl;
    }

    return 0;
}
