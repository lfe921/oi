#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
struct getval{
	int len,ret;
	void upd(int &mx1,int &mx2,int now){
		(mx1<=now)?(mx2=mx1,mx1=now):(mx2=(mx2<now?now:mx2));
	}
	int dfs(int x,int pa){
		int mx1=0,mx2=0;
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].t==pa)continue;
			upd(mx1,mx2,dfs(e[i].t,x));
		}
		if(mx1+mx2+1>=len){ret++;return 0;}
		return mx1+1;
	}
	int get(int L){
		len=L,ret=0,dfs(1,0);return ret;
	}
}f;
namespace Binary_Search{
	int ans[100005];
	void B_S(int lid,int rid,int l,int r){
		if(lid>rid)return;
		if(l==r){
			for(int i=lid;i<=rid;i++)
				ans[i]=l;return;
		}
		int mid=(lid+rid)>>1;
		ans[mid]=f.get(mid);
		B_S(lid,mid-1,ans[mid],r);
		B_S(mid+1,rid,l,ans[mid]);
	}
	void solve(){
		B_S(1,n,0,n);
		for(int i=1;i<=n;i++)printf("%d\n", ans[i]);
	}
}
int main(){
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
//	for(int i=1;i<=n;i++)printf("%d\n", f.get(i));
	Binary_Search::solve();
	return 0; 
}
