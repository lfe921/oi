#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int n,m,x,y;
struct edge {
	int f,t,ne;//from to next
} a[200005];
int head[200005],edgenum;
void add(int f,int t) {
	a[++edgenum].ne=head[f];
	a[edgenum].f=f;
	a[edgenum].t=t;
	head[f]=edgenum;
}
bool vis[100005];
int dp[100005];//dpµã
void huaji(int arrive) {
	if(dp[arrive])return;
	dp[arrive]=1;
	for(int j=head[arrive]; j; j=a[j].ne) {
		huaji(a[j].t);
		dp[arrive]=max(dp[arrive],dp[a[j].t]+1);
	}
}
int main() {
	scanf("%d%d", &n, &m);
	for(int i=1; i<=m; i++) {
		scanf("%d%d", &x, &y);
		add(y,x);
	}
	for(int i=1; i<=n; i++) {
		huaji(i);
		printf("%d\n", dp[i]);
	}
	return 0;
}
/*
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int n,m,x,y;
struct edge {
	int f,t,ne;//from to next
} a[200005];
int head[200005],edgenum;
void add(int f,int t) {
	a[++edgenum].ne=head[f];
	a[edgenum].f=f;
	a[edgenum].t=t;
	head[f]=edgenum;
}
int dp[100005];//dpµã
int main() {
	scanf("%d%d", &n, &m);
	for(int i=1; i<=n; i++)dp[i]=1;
	for(int i=1; i<=m; i++) {
		scanf("%d%d", &x, &y);
		add(x,y);
	}
	for(int i=1; i<=m; i++) {
		dp[a[i].t]=max(dp[a[i].t],dp[a[i].f]+1);
		//cout<<dp[a[i].f]<<"huaji"<<endl;
	}
	for(int i=1; i<=n; i++) {
		printf("%d\n", dp[i]);
	}
}*/
