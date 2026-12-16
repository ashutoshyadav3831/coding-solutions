# POWFUSE

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Power Fusion

You are given a multiset of $N$ positive integers $A_1, A_2, \ldots, A_N$.

In one operation, you may choose two elements $X$ and $Y$ whose sum is an integer power of two, remove them, and insert one copy of $X + Y$ into the multiset. Choosing $X = Y$ is allowed only if the multiset contains at least two copies of $X$.

Is it possible to perform these operations so that exactly one element remains? If so, find such a sequence of operations.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of two lines of input.
- The first line of each test case contains a single integer $N$ — the size of the multiset.
- The second line contains $N$ space-separated integers $A_1, A_2, \ldots, A_N$.
### Output Format

For each test case:

- if it is impossible to leave exactly one element, output `NO` on a single line;
- otherwise, output `YES` on one line, followed by $N - 1$ lines, each containing two space-separated integers $X$ and $Y$ — the values merged in that operation, in the order in which the operations are performed.

If there are multiple valid sequences, you may output any of them.

Each letter of `YES` and `NO` may be printed in either uppercase or lowercase.

### Constraints
- $1 \leq T \leq 10^5$
- $2 \leq N \leq 2 \cdot 10^5$
- $1 \leq A_i \leq 10^9$
- The sum of $N$ over all test cases does not exceed $2 \cdot 10^5$.
### Sample 1:
Input
Output
```
4
4
1 1 2 4
3
1 2 4
3
3 5 8
4
1 1 1 5

```
```
YES
1 1
2 2
4 4
NO
YES
3 5
8 8
NO

```
### Explanation:

 **Test case 1:** The multiset changes as follows:

$$
\{1, 1, 2, 4\} \to \{2, 2, 4\} \to \{4, 4\} \to \{8\}.
$$

 **Test case 2:** No two elements sum to a power of two, so no operation can be performed.

 **Test case 3:** Merge $3$ and $5$ into $8$, then merge the two copies of $8$ into $16$.

 **Test case 4:** The only possible first operation merges two copies of $1$, giving $\{1, 2, 5\}$, where no two elements sum to a power of two.

## Solution

**Language:** C++  
**Runtime:** 1.41 s  
**Memory:** N/A  
**Submitted:** 2026-12-16T14:56:03.424Z  

```cpp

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


```

---

[View on CodeChef](https://www.codechef.com/problems/POWFUSE)