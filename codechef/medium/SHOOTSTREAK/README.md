# SHOOTSTREAK

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Shooting Streak

Chef is playing a game in which he shoots at a target $N$ times. You are given a binary string $S$ of length $N$, where $S_i$ is `1` if Chef **made** the $i$-th shot (hit the target), and `0` if he missed it.

Chef's score is initially $0$, and it changes as follows:

- Whenever Chef makes a shot and he also made the previous shot, his score increases by $2$.
- Whenever Chef makes a shot, but he missed the previous shot or this is his first shot, his score increases by $1$.
- Whenever Chef misses a shot, his score does not change.

Find Chef's final score.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of two lines of input.
- The first line of each test case contains a single integer $N$ — the number of shots.
- The second line contains the binary string $S$.
### Output Format

For each test case, output on a new line Chef's final score.

### Constraints
- $1 \leq T \leq 100$
- $2 \leq N \leq 100$
- $S$ has length $N$ and consists only of the characters `0` and `1`.
### Sample 1:
Input
Output
```
3
5
11101
4
0110
3
000
```
```
6
3
0
```
### Explanation:

 **Test case $1$:** Chef gets $1$ point for the first shot, since it has no previous shot. He gets $2$ points for each of the second and third shots. He misses the fourth shot, so he gets only $1$ point for the fifth shot. The final score is $1 + 2 + 2 + 0 + 1 = 6$.

 **Test case $2$:** Chef gets $1$ point for the second shot and $2$ points for the third shot, for a total of $3$.

 **Test case $3$:** Chef misses all the shots, so his score stays $0$.

## Solution

**Language:** C++  
**Runtime:** 0.00 s  
**Memory:** N/A  
**Submitted:** 2026-12-23T14:43:15.914Z  

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
	// your code goes here
	int t;
	cin>>t;
	while(t--){
	    int n,count=0;
	    cin>>n;
	    string s;
	    cin>>s;
	    if(s[0]=='1'){
	        count+=1;
	    }
	    for(int i=1;i<n;i++){
	        if(s[i]=='1'){
	            if(s[i-1]=='1'){
	                count+=2;
	            }else{
	                count+=1;
	            }
	        }
	    }
	    cout<<count<<endl;
	}

}

```

---

[View on CodeChef](https://www.codechef.com/problems/SHOOTSTREAK)