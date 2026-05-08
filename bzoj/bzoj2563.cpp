#include<bits/stdc++.h>
using namespace std;
int n,m,u,v;
double a[10005],w,ans;
int main() {
	scanf("%d%d", &n, &m);
	for(int i=1;i<=n;i++)scanf("%lf", &a[i]);
	for(int i=1;i<=m;i++){
		scanf("%d%d%lf", &u, &v, &w);
		a[u]+=w/2.0,a[v]+=w/2.0;
	}
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++){
		if(i&1)ans-=a[i];
		else ans+=a[i];
	}
	printf("%d\n", (int)ans);
	return 0;
}
/*
4 4
6
4
-1
-2
1 2 1
2 3 6
3 4 3
1 4 5
*/
