
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long x, y, sum;
};

struct Compare {
    bool operator()(Node a, Node b) {
        if(max(a.x, a.y) != max(b.x, b.y))
            return max(a.x, a.y) < max(b.x, b.y);

        return a.sum < b.sum;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while(t--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        long long total = 0;

        for(int i = 0; i < n; i++) {
            cin >> a[i];
            total += a[i];
        }

        if((total & (total - 1)) != 0) {
            cout << "NO\n";
            continue;
        }

        unordered_map<long long, int> cnt;
        priority_queue<Node, vector<Node>, Compare> pq;

        auto add = [&](long long x) {
            cnt[x]++;

            for(long long p = 1; p <= total; p *= 2) {
                if(p > x) {
                    long long y = p - x;

                    if(cnt[y] > 0 && (x != y || cnt[x] >= 2))
                        pq.push({x, y, p});
                }

                if(p > total / 2)
                    break;
            }
        };

        for(auto x : a)
            add(x);

        vector<pair<long long, long long>> ans;

        while(ans.size() < n - 1) {
            bool found = false;

            while(!pq.empty()) {
                Node cur = pq.top();
                pq.pop();

                long long x = cur.x;
                long long y = cur.y;

                if(cnt[x] > 0 && cnt[y] > 0 &&
                   (x != y || cnt[x] >= 2)) {

                    cnt[x]--;
                    cnt[y]--;

                    if(cnt[x] == 0)
                        cnt.erase(x);

                    if(cnt[y] == 0)
                        cnt.erase(y);

                    ans.push_back({x, y});

                    add(cur.sum);

                    found = true;
                    break;
                }
            }

            if(!found)
                break;
        }

        if(ans.size() != n - 1) {
            cout << "NO\n";
        }
        else {
            cout << "YES\n";

            for(auto p : ans)
                cout << p.first << " " << p.second << "\n";
        }
    }

    return 0;
}

