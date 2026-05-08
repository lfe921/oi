//https://loj.ac/article/567×îÏÂÃæ. 
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,hf,eot,mid;
struct edge{
	int u,v,w,op;
}a[500005],e[1000005];
bool cmp(edge A,edge B){return A.w<B.w;}
pair<ll,int> ans;
int fa[200005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void check(){
	for(int i=1;i<=n;i++)fa[i]=i;ans=make_pair(0,0);
	int B_num=1,W_num=m,need=n&1?n-1:n-2;
	for(eot=0;B_num<=m&&W_num>=1;){
		if(mid-a[B_num].w>a[W_num].w)
				e[++eot]=(edge){a[B_num].u,a[B_num].v,mid-a[B_num].w,1},B_num++;
		else	e[++eot]=(edge){a[W_num].u,a[W_num].v,    a[W_num].w,0},W_num--;
	}
	for(;B_num<=m;B_num++)e[++eot]=(edge){a[B_num].u,a[B_num].v,mid-a[B_num].w,1};
	for(;W_num>=1;W_num--)e[++eot]=(edge){a[W_num].u,a[W_num].v,    a[W_num].w,0};
	for(int i=1;i<=eot&&need;i++)if(find(e[i].u)!=find(e[i].v)){
		fa[fa[e[i].u]]=fa[e[i].v],ans.first+=e[i].w,ans.second+=e[i].op,need--;
	}
}
ll ret;
int main(){
	n=read(),m=read(),hf=(n-1)/2;
	for(int i=1;i<=m;i++)
		a[i].u=read(),a[i].v=read(),a[i].w=read();
	sort(a+1,a+1+m,cmp);
	for(ll l=0,r=2000000000;l<=r;){
		mid=(l+r)>>1;check();
		if(ans.second<=hf)l=mid+1,ret=ans.first-(ll)mid*hf;
		else r=mid-1;
	}
	printf("%lld\n", ret);
	return 0;
}
