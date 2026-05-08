#include<iostream>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
struct Edge {
	int next,from,to;
} edge[100001];
int edgenum,tot,head[100001];
void add(int a,int b) {
	edgenum++; 
	edge[edgenum].next=head[a];
	edge[edgenum].from =a;
	edge[edgenum].to=b;
	head[a]=edgenum;
}
int in[100001],out[100001];
void dfs(int x) {
	in[x]=++tot;
	for(int u=head[x]; u; u=edge[u].next) {
		dfs(edge[u].to);
	}
	out[x]=tot;
}
int n,u,v,m,x;
char pu;
int a[100001];
int lowbit(int x) {
	return x & -x;
}
void update(int x,int val) {
	while(x<=n) {
		a[x]+=val;
		x+=lowbit(x);
	}
}
int query(int x) {
	int sum=0;
	while(x) {
		sum+=a[x];
		x-=lowbit(x);
	}
	return sum;
}
bool vis[100001];
int main() {
	scanf("%d", &n);
	for(int i=1; i<n; i++) {
		scanf("%d%d", &u, &v);
		add(u,v);
	}
	for(int i=1; i<=n; i++) {
		update(i,1);
		vis[i]=1;
	}
	dfs(1);
	scanf("%d", &m); 
	while(m) {
		cin>>pu;
		scanf("%d", &x);
		if(pu=='C') {
			if(vis[x]==1) {
				update(in[x],-1);
			} else {
				update(in[x],1);
			}
			vis[x]=1-vis[x];
		} else {
			printf("%d\n", query(out[x])-query(in[x]-1));
		}
		m--;
	}
	return 0;
}
