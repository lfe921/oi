#include<bits/stdc++.h>
using namespace std;
int sw(int x) {
	while(x>=10)x/=10;
	return x;
}
int get(int x) {
	int ans=0;
	if(x>10) {
		if(x%10>=sw(x)){
			
		}
		else{
			
		}
	} else ans+=x;
	return ans;
}
int main() {
	int l,r;
	scanf("%d%d", &l, &r);
	printf("%d\n", get(r)-get(l-1));
}
