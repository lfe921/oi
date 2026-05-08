#include<bits/stdc++.h>
#define ll long long
#define modd 1000000007
using namespace std;
int k,a[15],len,tot,ans;
ll n,dis[400001],f[15][15000][2],siz[15000],totnum,num[15000];
struct node {
	int x,y;
	ll val;
	node(int u,int v) {
		x=u,y=v;
		val=(ll)siz[num[u]]*siz[num[v]];
	}
};
priority_queue<node> q;
bool operator<(node u,node v) {return u.val<v.val;}
bool cmp(int u,int v) {return siz[u]>siz[v];}
void dfs(int u,int v,ll kk) {
	if(v>len) {dis[++tot]=kk;return;}
	if(!kk) return;
	for(int i=u; i<10; i++) dfs(i,v+1,kk*i);
}
int main() {
	scanf("%lld%d",&n,&k);
	while(n) {a[++len]=n%10;n/=10;}
	dfs(0,0,1);
	dis[++tot]=0;
	sort(dis+1,dis+tot+1);
	tot=unique(dis+1,dis+tot+1)-dis-1;
	f[0][2][0]=1;
	for(int i=0; i<=len; i++)
		for(int j=1; j<=tot; j++)
			for(int k=0; k<=1; k++)
				if(f[i][j][k])
					for(int z=i?1:0; z<10; z++)
						f[i+1][lower_bound(dis+1,dis+tot+1,dis[j]*z)-dis][k+z>a[i+1]]+=f[i][j][k];
	for(int i=1; i<=tot; i++) {
		num[i]=i;
		for(int j=1; j<len; j++) siz[i]+=f[j][i][0]+f[j][i][1];
		siz[i]+=f[len][i][0];
	}
	sort(num+2,num+tot+1,cmp);
	q.push(node(2,2));
	while(!q.empty()) {
		node tmp=q.top();
		q.pop();
		ans=(ans+tmp.val)%modd;
		totnum++;
		if(totnum==k) break;
		if(tmp.x!=tmp.y) {
			ans=(ans+tmp.val)%modd;
			totnum++;
			if(totnum==k) break;
			q.push(node(tmp.x+1,tmp.y));
		}
		if(tmp.x==2) q.push(node(tmp.x,tmp.y+1));
	}
	printf("%d\n",ans);
	return 0;
}
