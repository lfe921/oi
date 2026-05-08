#include<bits/stdc++.h>
#include<queue>
#define maxn 800005
#define ll long long
#define rep(i,a,b) for(ll i=a;i<=b;i++)
#define dep(i,a,b) for(ll i=a;i>=b;i--)
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
void write(ll x){
	if(x>=10)write(x/10);
	putchar(x%10+'0');
}
void print(ll x){write(x);puts("");}
ll n,aa,b,c,edgenum,head[maxn],tot;
struct Edge{
	ll f,t,id;
}a[maxn];
void add_(ll u,ll v,ll idd){
	a[++edgenum]=(Edge){u,v,idd};
}
bool cmp(Edge A,Edge B){
	if(A.f==B.f)return A.t<B.t;
	return A.f<B.f;
}
struct edge{
	ll v,nxt;
}e[maxn];
void addedge(ll u,ll v){
	e[++tot]=(edge){v,head[u]};
	head[u]=tot;
}
queue<ll> q;
bool vis[maxn];ll val[maxn],tmp=0;
void bfs(ll x){
	rep(i,1,n)vis[i]=0,val[i]=0;
	q.push(x);vis[x]=1;val[x]=1;
	while(!q.empty()){
	//	if(x==tmp)cout<<"wxh"<<endl;
		ll hd=q.front();q.pop();
	//	cout<<hd<<endl;
		for(ll i=head[hd];i;i=e[i].nxt){
	//	if(x==tmp)cout<<"wxh"<<endl;
			if(!vis[e[i].v]){
	//			cout<<e[i].v<<" "<<val[e[i].v]<<endl;
				val[e[i].v]=val[hd]+1;
				q.push(e[i].v),vis[e[i].v]=1;
			}
		}
	}
	tmp=1;rep(i,2,n)if(val[i]>val[tmp])tmp=i;
}
int main(){
	n=read();n-=2;
	rep(i,1,n){
		aa=read(),b=read(),c=read();
		if(aa>b)swap(aa,b);if(aa>c)swap(aa,c);if(b>c)swap(b,c);
		add_(aa,b,i),add_(aa,c,i),add_(b,c,i);
	}
	sort(a+1,a+1+edgenum,cmp);
	rep(i,2,edgenum)if(a[i].f==a[i-1].f&&a[i].t==a[i-1].t)
		addedge(a[i-1].id,a[i].id),addedge(a[i].id,a[i-1].id);
	bfs(1);bfs(tmp);
//	rep(i,1,n)cout<<val[i]<<" ";cout<<endl;
	print(val[tmp]);
	return 0;
}
/*
6
1 2 4
2 3 4
1 4 5
1 5 6
*/
