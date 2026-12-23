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
