#include <bits/stdc++.h>
using namespace std;

int main() {
	int t;
	cin>>t;
	while(t--){
	    int w,x,y,z;
	    cin>>w>>x>>y>>z;
	    if((z*y)+w<x){
	        cout<<"unfilled\n";
	    }else if((z*y)+w==x){
	        cout<<"filled\n";
	    }else{
	        cout<<"overflow\n";
	    }
	}

}
