#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
const int N=10010,M=100010;
int n,m,fr,to,head[N],tot,use[N];
bool vis[N];	long long ans,ans1,ans2;
struct edge {
	int next,t;
} a[M<<1];
void add(int ff,int tt) {
	a[++tot].next=head[ff];
	a[tot].t=tt;
	head[ff]=tot;
}
void addedge(int x,int y) {
	add(x,y);
	add(y,x);
}
void dfs(int arr,int check) {
	vis[arr]=1;
	use[arr]=check;
	if(check==2) ans1++;
	else ans2++;
	for(int j=head[arr];j; j=a[j].next) {
		if(!vis[a[j].t]) dfs(a[j].t,check^1);
		else{
			if(use[a[j].t]==check){
				printf("Impossible\n");
				exit(0);
			}
		}
	}
}
int main() {
	scanf("%d%d", &n, &m);
	for(int i=1; i<=m; i++) {
		scanf("%d%d", &fr, &to);
		addedge(fr,to);
	}
	for(int i=1; i<=n; i++) {
		if(!vis[i]) {
			ans1=ans2=0;
			dfs(i,2);
			ans+=min(ans1,ans2);
		}
	}
	printf("%lld\n", ans);
	return 0;
}
