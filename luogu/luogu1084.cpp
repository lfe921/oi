#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(ll i=a;i<=b;i++)
#define dep(i,a,b) for(ll i=a;i>=b;i--)
#define wxh cout<<"vanilla"<<endl;
#define rd(i) i=read()
#define addedge rd(u),rd(v),rd(w),add(u,v,w),add(v,u,w)
#define maxn 50005
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	while(isdigit(ch))x=x*10+ch-'0',ch=getchar();
	return x*f;
}
ll n,m,head[maxn],tot,f[maxn][21],dis[maxn][21],u,v,w;
struct edge{
	ll t,nxt,dis;
}e[maxn*2];
void add(ll u,ll v,ll w){
	e[++tot]=(edge){v,head[u],w};
	head[u]=tot;
}
void dfs(ll now,ll pa,ll length_that_have_walked){
	f[now][0]=pa;dis[now][0]=length_that_have_walked;
	rep(i,1,20){
		f[now][i]=f[f[now][i-1]][i-1],
		dis[now][i]=dis[now][i-1]+dis[f[now][i-1]][i-1];
	}
	for(ll i=head[now];i;i=e[i].nxt)
		if(e[i].t!=pa)dfs(e[i].t,now,e[i].dis);
}
bool vis[maxn],use[maxn];
ll ans=-1,tota,totb,ar[maxn],minn[maxn],toprest[maxn];
struct node{
	ll id,val;
}a[maxn],b[maxn];
void reset(){
	rep(i,1,n)vis[i]=toprest[i]=0;
	rep(i,1,m)use[i]=0;
}
ll chkson(ll x,ll pa){
	if(vis[x])return 1;
	ll tmp1=1,tmp2=0;
	for(ll i=head[x];i!=-1;i=e[i].nxt){
		if(e[i].t==pa)continue;
		tmp2=1;
		if(!chkson(e[i].t,x)){
			tmp1=0;
			if(x==1){
				b[++totb].id=e[i].t;
				b[totb].val=e[i].dis;
			}
			else return 0;
		}
	}
	if(!tmp2)return 0;
	return tmp1;
}
bool cmp(node x,node y){return x.val>y.val;}
bool check(ll x){
	reset();ll tmp,cnt;tota=totb=0;
	rep(i,1,m){
		tmp=ar[i],cnt=0;
		dep(j,20,0)if(f[tmp][j]>1&&cnt+dis[tmp][j]<=x)
			cnt+=dis[tmp][j],tmp=f[tmp][j];
		if(f[tmp][0]==1&&cnt+dis[tmp][0]<=x){
			a[++tota].val=x-cnt-dis[tmp][0],a[tota].id=i;
			if(!toprest[tmp]||a[tota].val<minn[tmp]){
				minn[tmp]=a[tota].val;toprest[tmp]=i;//cout<<"!!!"<<tmp<<": "<<toprest[tmp]<<" "<<i<<endl;
			}
		}else vis[tmp]=1;
		//cout<<i<<": "<<tmp<<" "<<cnt<<" "<<tota<<endl;
	}
	if(chkson(1,0))return 1;
	//cout<<"vanilla    "<<totb<<endl;
	sort(a+1,a+1+tota,cmp);sort(b+1,b+1+totb,cmp);
//	cout<<endl<<"tota: "<<tota<<endl;
//	rep(i,1,tota)cout<<a[i].id<<" ";cout<<endl;
//	rep(i,1,tota)cout<<a[i].val<<" ";cout<<endl;
//	cout<<"totb: "<<totb<<endl;
//	rep(i,1,totb)cout<<b[i].id<<" ";cout<<endl;
//	rep(i,1,totb)cout<<b[i].val<<" ";cout<<endl;
//	cout<<endl;
	ll now=1;use[0]=1;
//	for(ll i=1;i<=totb;i++){
//		cout<<i<<" "<<use[toprest[b[i].id]]<<endl;
//	}
	rep(i,1,totb){
		if(!use[toprest[b[i].id]]){
//			cout<<b[i].id<<" "<<toprest[b[i].id]<<" ";
			use[toprest[b[i].id]]=1;
			continue;
		}
//			cout<<endl;
		while(now<=tota&&(use[a[now].id]||a[now].val<b[i].val))now++;
//		cout<<i<<" "<<a[now].id<<" ";wxh;
		if(now>tota)return 0;
		use[a[now].id]=1;
	}
	return 1;
}
void erfen(){
	ll l=0,r=500000;
	while(l<=r){
		ll mid=(l+r)>>1;//cout<<l<<" "<<mid<<" "<<r<<endl;
		if(check(mid))r=mid-1,ans=mid;
		else l=mid+1;
		//if(mid==10)cout<<check(mid)<<endl;
	}
	printf("%lld\n", ans);
}
int main(){
	rd(n);rep(i,1,n)head[i]=-1;
	rep(i,1,n-1)addedge;
	dfs(1,0,0);
	rd(m);rep(i,1,m)rd(ar[i]);
	erfen();
	return 0;
}
