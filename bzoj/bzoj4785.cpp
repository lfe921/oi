//https://www.cnblogs.com/GXZlegend/p/7076672.html
#include<bits/stdc++.h>
#define lid id<<1
#define rid lid|1
#define mod 998244353
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,sz,ans,root[400005];
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)(1LL*x*x)%mod)
		if(y&1)ret=(1LL*ret*x)%mod;
	return ret;
}
struct seg_tree{
	int ls,rs,p;
}s[36000005];
void build(int id,int l,int r){
	sz=max(sz,id);if(l==r)return;int mid=(l+r)>>1;
	build(lid,l,mid);build(rid,mid+1,r);
}
int merge(int p1,int p2){
	return ((ll)p1*p2%mod+(ll)(1-p1+mod)*(1-p2+mod)%mod)%mod;
}
void modify2(int &rt,int l,int r,int L,int R,int P){
	if(!rt)rt=++sz,s[rt].p=1;
	if(l==L&&r==R){s[rt].p=merge(s[rt].p,P);return;}
	int mid=(l+r)>>1;
	if(mid>=R)modify2(s[rt].ls,l,mid,L,R,P);
	else if(mid<L)modify2(s[rt].rs,mid+1,r,L,R,P);
	else modify2(s[rt].ls,l,mid,L,mid,P),modify2(s[rt].rs,mid+1,r,mid+1,R,P);
}
void modify1(int id,int l,int r,int L,int R,int _L,int _R,int P){
	if(l==L&&r==R){modify2(root[id],0,n+1,_L,_R,P);return;}
	int mid=(l+r)>>1;
	if(mid>=R)modify1(lid,l,mid,L,R,_L,_R,P);
	else if(mid<L)modify1(rid,mid+1,r,L,R,_L,_R,P);
	else modify1(lid,l,mid,L,mid,_L,_R,P),modify1(rid,mid+1,r,mid+1,R,_L,_R,P);
}
void query2(int &rt,int l,int r,int po){
	if(!rt)return;ans=merge(ans,s[rt].p);
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=po)query2(s[rt].ls,l,mid,po);
	else query2(s[rt].rs,mid+1,r,po);
}
void query1(int id,int l,int r,int L,int R){
	if(root[id])query2(root[id],0,n+1,R);//标记永久化. 
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=L)query1(lid,l,mid,L,R);
	else query1(rid,mid+1,r,L,R);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	build(1,1,n);
	for(int tp,l,r,P;m--;){
		tp=read(),l=read(),r=read();
		if(tp==1){
			P=Q_P(r-l+1,mod-2);
			
			//一点在[1,l-1],一点在[l,r] -> 1-P. 
			if(l>1){
				modify1(1,1,n,1,l-1,l,r,(1-P+mod)%mod);
				modify2(root[0],1,n,1,l-1,0);//[1,l-1]在修改后不可能不变. 
			}
			
			//一点在[l,r],一点在[r+1,n] -> 1-P. 
			if(r<n){
				modify1(1,1,n,l,r,r+1,n,(1-P+mod)%mod);
				modify2(root[0],1,n,r+1,n,0);//[r+1,n]在修改后不可能不变. 
			}
			
			//一点在[l,r],一点在[l,r] -> 1-2*P. 
			if(l!=r){
				modify1(1,1,n,l,r,l,r,(1-(P<<1)+(mod<<1))%mod);
			}
			
			//l==1 -> r处的前缀和是否等于后缀和. 
			modify2(root[0],1,n,l,r,P);//改变自己->不改变相同的概率. 
		}
		else {
			ans=1;
			if(l!=1)query1(1,1,n,l-1,r);//询问l-1和r一样的概率. 
			else query2(root[0],1,n,r);//询问r处的前缀和是否等于后缀和. 
			printf("%d\n", ans);
		}
	}
	return 0;
}
