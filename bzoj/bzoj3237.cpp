#include<bits/stdc++.h>
#define ll long long
#define mod 1000000061
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,ans[100005];
struct edge{
	int u,v;bool out;
}e[200005];
struct query{
	int cnum,c[5];
}q[100005];
namespace bcj{
	int top,fa[100005];
	struct rem{int x,y;}s[1600005];
	int find(int x){
		if(fa[x]==x)return x;
		int pa=find(fa[x]);
		s[++top]=(rem){x,fa[x]};
		return fa[x]=pa;
	}
	void link(int x,int y){
		x=find(x),y=find(y);
		if(x==y)return;
		s[++top]=(rem){fa[x],fa[fa[x]]};
		fa[fa[x]]=fa[y];
	}
	void debug(){
		for(int i=1;i<=n;i++)cout<<fa[i]<<" ";cout<<endl; 
	}
}
using namespace bcj;
void cdq(int l,int r){
//	cout<<l<<" "<<r<<endl;debug();
	if(l==r){
		for(int i=1;i<=q[l].cnum;i++){
			if(find(e[q[l].c[i]].u)!=find(e[q[l].c[i]].v))
				goto disconnected;
		}
		ans[l]=1;disconnected:;return;
	}
	int mid=(l+r)>>1;
	for(int i=l;i<=mid;i++)
		for(int j=1;j<=q[i].cnum;j++)
			e[q[i].c[j]].out=1;
	int Top=top;
	for(int i=mid+1;i<=r;i++){
		for(int j=1;j<=q[i].cnum;j++){
			if(!e[q[i].c[j]].out)link(e[q[i].c[j]].u,e[q[i].c[j]].v);
		}
	}
	for(int i=l;i<=mid;i++)
		for(int j=1;j<=q[i].cnum;j++)
			e[q[i].c[j]].out=0;
	cdq(l,mid);
	for(int i=top;i>Top;i--)
		fa[s[i].x]=s[i].y;
	top=Top;
	for(int i=mid+1;i<=r;i++)
		for(int j=1;j<=q[i].cnum;j++)
			e[q[i].c[j]].out=1;
	for(int i=l;i<=mid;i++){
		for(int j=1;j<=q[i].cnum;j++){
			if(!e[q[i].c[j]].out)link(e[q[i].c[j]].u,e[q[i].c[j]].v);
		}
	}
	for(int i=mid+1;i<=r;i++)
		for(int j=1;j<=q[i].cnum;j++)
			e[q[i].c[j]].out=0;
	cdq(mid+1,r);
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++)
		e[i].u=read(),e[i].v=read(),e[i].out=0;
	k=read();
	for(int i=1;i<=k;i++){
		q[i].cnum=read();
		for(int j=1;j<=q[i].cnum;j++)
			q[i].c[j]=read(),e[q[i].c[j]].out=1;
	}
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=m;i++)if(!e[i].out)
		if(find(e[i].u)!=find(e[i].v))
			fa[fa[e[i].u]]=fa[e[i].v];
//	cout<<"pause"<<endl;debug();
	for(int i=1;i<=m;i++)e[i].out=0;
	cdq(1,k);
	for(int i=1;i<=k;i++)
		puts(ans[i]?"Connected":"Disconnected");
	return 0;
}
