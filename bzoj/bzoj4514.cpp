#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace SHAI{
	int prime[3500],pcnt;
	bool no_prime[32000];
	int init(){
		for(int i=2;i<32000;i++){
			if(!no_prime[i])prime[++pcnt]=i;
			for(int j=1;j<=pcnt&&i*prime[j]<32000;j++){
				no_prime[i*prime[j]]=1;
				if(i%prime[j]==0)break;
			}
		}
		return 0;
	}
	int Init=init();
}
using namespace SHAI;
namespace cost_flow{
	ll Flow,Cost;
	int eot=1,head[205],st,ed;
	struct edge{
		int f,t,nxt;ll w,cost;
	}e[40205];
	void add(int u,int v,ll w,ll cost){
		e[++eot]=(edge){u,v,head[u],w, cost};head[u]=eot;
		e[++eot]=(edge){v,u,head[v],0,-cost};head[v]=eot;
	}
	int q[205],hd,tl,from[205];
	ll d[205];bool vis[205];
	bool spfa(){
		memset(d,0x3f,sizeof(d));
		memset(from,0,sizeof(from));
		hd=0,tl=1,q[0]=st,vis[st]=1,d[st]=0;
		for(int x;hd!=tl;){
			x=q[hd++],vis[x]=0;if(hd>200)hd=0;
			for(int i=head[x];i;i=e[i].nxt){
				if(e[i].w&&d[e[i].t]>d[x]+e[i].cost){
				//	cout<<"spfa_from "<<x<<" to "<<e[i].t<<" "<<d[e[i].t]<<" "<<d[x]<<" + "<<e[i].cost<<endl;
					d[e[i].t]=d[x]+e[i].cost;
					from[e[i].t]=i;
					if(!vis[e[i].t]){
						vis[e[i].t]=1,q[tl++]=e[i].t;
						if(tl>200)tl=0;
					}
				}
			}
		}
	//	cout<<"Finished\n";
		return (from[ed]!=0);
	}
	bool check_cost(){
	//	cout<<d[ed]<<endl;
		ll mn=1000000000000LL;
		for(int i=from[ed];i;i=from[e[i].f])mn=min(mn,e[i].w);
		if(Cost+d[ed]*mn<=0){
		//	cout<<mn<<endl;
			for(int i=from[ed];i;i=from[e[i].f])
				e[i].w-=mn,e[i^1].w+=mn;
			Flow+=mn,Cost+=mn*d[ed];
			return 1;
		}
		else {Flow+=(-Cost/d[ed]);return 0;}
		/*
		费用流终止条件为没有可流的边或费用总和不满足要求，所以我们要记录每次跑完最小费用后的费用总和. 
		当它要超出规定范围时，我们要把答案加上临界值再退出. 
		比如跑完一次最小费用后，之前答案的费用总和为-4，而这次要增加的为2（流量）*4（本次的费用），那么我们不能全部跑完2个流量，但可以只跑1个流量. 
		所以要ans+=之前的费用总和/本次费用. 
		*/
	}
	bool mcfx(){return spfa()&&check_cost();}
}
using namespace cost_flow;
int n,a[205],b[205];
ll c[205];
int q1[205],tp1,q2[205],tp2;
bool check(int i,int j){
	if(a[i]==0||a[j]==0||((a[i]%a[j])&&(a[j]%a[i])))return 0;
	int bei=(a[i]%a[j])?a[j]/a[i]:a[i]/a[j];
	for(int p=1;p<=pcnt&&prime[p]<bei;p++)if(bei%prime[p]==0)
	return 0;return 1;
}
void build(){
	st=0,ed=n+1;
	for(int i=1;i<=tp1;i++)
		add(st,q1[i],b[q1[i]],0);
	for(int i=1;i<=tp2;i++)
		add(q2[i],ed,b[q2[i]],0);
	for(int i=1;i<=tp1;i++)for(int j=1;j<=tp2;j++)
		if(check(q1[i],q2[j]))add(q1[i],q2[j],1000000000000LL,-c[q1[i]]*c[q2[j]]);
}
void solve(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)b[i]=read();
	for(int i=1;i<=n;i++)c[i]=read();
	for(int i=1,j,sum;i<=n;i++){
		for(j=1,sum=0;j<=pcnt;j++)
			for(int A=a[i];A%prime[j]==0;A/=prime[j])sum++;
		sum&1?q1[++tp1]=i:q2[++tp2]=i; 
	}
//	for(int i=1;i<=tp1;i++)cout<<q1[i]<<" ";cout<<endl;
//	for(int i=1;i<=tp2;i++)cout<<q2[i]<<" ";cout<<endl;
//	cerr<<"read"<<endl;
	build();
//	cerr<<"build"<<endl;
	for(;mcfx(););
	printf("%lld\n", Flow);
}
int main(){
	solve();
	return 0;
}
