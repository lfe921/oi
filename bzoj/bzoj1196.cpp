#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,K,m,ans,fa[10005];
struct edge{int x,y,c1,c2;}e[20005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
bool check(int x){
	for(int i=1;i<=n;i++)fa[i]=i;
	int cnt=0;
	for(int i=1;i<=m;i++){
		if(e[i].c1>x)continue;
		int p=find(e[i].x),q=find(e[i].y);
		if(p!=q)fa[p]=q,cnt++;
	}
	if(cnt<K)return 0;
	for(int i=1;i<=m;i++){
		if(e[i].c2>x)continue;
		int p=find(e[i].x),q=find(e[i].y);
		if(p!=q)fa[p]=q,cnt++;
	}
	if(cnt!=n-1)return 0;
	return 1;
}
int main(){
	n=read(),K=read(),m=read();
	for(int i=1;i<m;i++)
	    e[i].x=read(),e[i].y=read(),e[i].c1=read(),e[i].c2=read();
	int l=1,r=30000,mid=(l+r)>>1;
	for(;l<=r;mid=(l+r)>>1){
		if(check(mid))ans=mid,r=mid-1;
		else l=mid+1;
	}
	return printf("%d",ans),0;
}
