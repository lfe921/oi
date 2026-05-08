#include<bits/stdc++.h>
#define mod 1000000000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,cnt,ans,_1_1_colored;
struct node{
	int x,y,w;
	void Read(const int &id){
		x=read(),y=read(),w=read();
		(x==1&&y==1)?_1_1_colored=id:w^=(!(x&1||y&1));
	}
}a[1000005];
void Rev(){for(int i=1;i<=cnt;i++)a[i].w^=1;}
int Q_P(int x,int y){
	int R=1;for(;y;y>>=1,x=1LL*x*x%mod)
		if(y&1)R=1LL*R*x%mod;return R;
}
namespace DSU{
	int fa[200005],v[200005];
	void reset(int N){
		for(int i=1;i<=N;i++)fa[i]=i,v[i]=0;
	}
	int find(int x){
		if(x==fa[x])return x;
		int f=find(fa[x]);
		v[x]^=v[fa[x]];return fa[x]=f;
	}
}
using namespace DSU;
void calc(){
	reset(n+m),fa[n+1]=1;int ret=0;
	for(int i=1,x,y,fx,fy;i<=cnt;i++){
		x=a[i].x,y=a[i].y+n,fx=find(x),fy=find(y);
		if(fx==fy){if(v[x]^v[y]^a[i].w)return;}
		v[fx]=v[x]^v[y]^a[i].w,fa[fx]=fy;
	}
	for(int i=n+m;i>=1;i--)ret+=(fa[i]==i);
	ans+=Q_P(2,ret-1),ans=ans<mod?ans:ans-mod;
}
int main(){
	n=read(),m=read(),cnt=read();
	for(int i=1;i<=cnt;i++)a[i].Read(i);
	if(!_1_1_colored)calc(),Rev(),calc();
	else a[_1_1_colored].w?Rev(),calc():calc();
	printf("%d\n", ans);
	return 0;
}
