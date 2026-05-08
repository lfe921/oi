#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#define maxn 1100
#define maxm 510000
using namespace std;
struct edge {
	int u,v,next;
	edge(int u0=0,int v0=0) {
		u=u0;
		v=v0;
	}
} e[maxm];
int n,m,head[maxn],color[maxn],dfn[maxn],low[maxn],cnt,nc,index;
bool mark[maxn];
vector < pair<int,int> > v;
vector <int> vec;
void addedge(int u,int v) {
	e[cnt]=edge(u,v);
	e[cnt].next=head[u];
	head[u]=cnt++;
}
void input() {
	vec.clear();
	cnt=nc=index=0;
	for(int i=0; i<=2*m; i++) {
		color[i]=head[i]=-1;
		mark[i]=false;
		dfn[i]=0;
	}
	v.clear();
	v.resize(m);
	for(int i=0; i<m; i++) {
		scanf("%d%d",&v[i].first,&v[i].second);
		if(v[i].first>v[i].second) swap(v[i].first,v[i].second);
	}
}
void tarjan(int s) {
	dfn[s]=low[s]=++index;
	mark[s]=true;
	vec.push_back(s);
	for(int i=head[s]; i!=-1; i=e[i].next) {
		int d=e[i].v;
		if(!dfn[d]) {
			tarjan(d);
			low[s]=min(low[d],low[s]);
		} else if(mark[d]) {
			low[s]=min(low[s],dfn[d]);
		}
	}
	if(dfn[s]==low[s]) {
		nc++;
		int d;
		do {
			d=vec.back();
			vec.pop_back();
			color[d]=nc;
			mark[d]=false;
		} while(d!=s);
	}
}
void solve() {
	for(int i=0; i<m; i++) {
		for(int j=i+1; j<m; j++) {
			if( v[i].first>=v[j].second || v[j].first>=v[i].second ) continue;
			if( ( v[i].first<=v[j].first && v[j].second<=v[i].second ) || ( v[j].first<=v[i].first && v[i].second<=v[j].second ) ) continue;
			addedge(i,j+m);
			addedge(i+m,j);
			addedge(j,i+m);
			addedge(j+m,i);
		}
	}
	for(int i=0; i<2*m; i++) {
		if(!dfn[i]) tarjan(i);
	}
	for(int i=0; i<m; i++) {
		if(color[i]==color[i+m]) {
			printf("the evil panda is lying again\n");
			return;
		}
	}
	printf("panda is telling the truth...\n");
}
int main() {
	while(scanf("%d%d",&n,&m)!=EOF) {
		input();
		solve();
	}
	return 0;
}
