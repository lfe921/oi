#include<bits/stdc++.h>
using namespace std;
int t,n,m,x,step;
void go(){
	while(step<n){
		int tmp=(step-x)/(m-1);
		if(tmp+step>n)tmp=n-step;
		if(tmp<=1)step++,(x+=m)%=step;
		else step+=tmp,(x+=m*tmp)%=step;
	}
}
int main(){
	scanf("%d", &t);
	while(t--){
		scanf("%d%d", &n, &m);
		x=0,step=1;go();
		x%=n;printf("%d\n", x+1);
	}
	return 0;
}
