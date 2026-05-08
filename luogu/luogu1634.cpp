#include<bits/stdc++.h>
using namespace std;
long long a,b;
long long qpow(long long di,long long mi){
	long long ans=1;
	while(mi){
		if(mi&1)ans*=di;
		di*=di;
		mi>>=1;
	}
	return ans;
}
int main(){
	scanf("%d%d", &a, &b);
	cout<<qpow(a+1,b)<<endl;
	return 0;
}
