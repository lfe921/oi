#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,need,ans,sum,eot,fa[50005];
struct node{int s,t,v,c;}a[100005];
struct edge{int s,t,v,c;}e[100005];
bool cmp(edge A,edge B){return A.v==B.v?A.c<B.c:A.v<B.v;}
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
bool check(int mid){
	sum=0;int all=0;
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=m;i++)
		e[i]=(edge){a[i].s,a[i].t,a[i].v,a[i].c};
	for(int i=1;i<=m;i++)if(!e[i].c)e[i].v+=mid;
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=m;i++){
		int x=find(e[i].s),y=find(e[i].t);
		if(x==y)continue;else {
			fa[y]=x,all+=(!e[i].c),sum+=e[i].v;
		}
	}
	return all>=need;
}
int main(){
	n=read(),m=read(),need=read();
	for(int i=1;i<=m;i++)
		a[i].s=read()+1,a[i].t=read()+1,a[i].v=read(),a[i].c=read();
	for(int l=-101,r=101,mid=0;l<=r;mid=(l+r)>>1)
		(check(mid))?(l=mid+1,ans=sum-need*mid):r=mid-1;
	printf("%d\n", ans);
	return 0;
}
/*
2 2 1
0 1 1 1
0 1 2 0
*/
