#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    int n;
    cin >> n;

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    // First query: erase element at 1-based position x
    int x;
    cin >> x;
    v.erase(v.begin() + (x - 1));

    // Second query: erase elements in 1-based range [a, b) on the updated vector
    int a, b;
    cin >> a >> b;
    v.erase(v.begin() + (a - 1), v.begin() + (b - 1));

    // Print new size and remaining elements
    cout << v.size() << "\n";
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) cout << " ";
        cout << v[i];
    }
    cout << "\n";
    return 0;
}
