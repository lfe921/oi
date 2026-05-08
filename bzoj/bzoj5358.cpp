#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int prime[10005],pcnt,idx[100005];//idx[i]:i是第几个质数.  
bool notprime[100005];
void init(){
	for(int i=2;i<=100000;i++){
		if(!notprime[i])prime[++pcnt]=i,idx[i]=pcnt;
		for(int j=1;j<=pcnt&&prime[j]*i<=100005;j++){
			notprime[prime[j]*i]=1;
			if(i%prime[j]==0)break;
		}
	}
}
int n,m,root[100005],sz;
struct JZM_tree{
	int sum,ls,rs;
}s[4000005];
void modify(int &id,int l,int r,int po,int ci){
	s[++sz]=s[id],id=sz;
	if(l==r){s[id].sum+=ci;return;}
	int mid=(l+r)>>1;
	if(mid>=po)modify(s[id].ls,l,mid,po,ci);
	else modify(s[id].rs,mid+1,r,po,ci);
}
int query(int id1,int id2,int l,int r,int po){
	if(l==r){return s[id2].sum-s[id1].sum;}
	int mid=(l+r)>>1;
	if(mid>=po)return query(s[id1].ls,s[id2].ls,l,mid,po);
	else return query(s[id1].rs,s[id2].rs,mid+1,r,po);
}
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int T=read();T--;){
		n=read(),m=read(),sz=0;
		for(int i=1,x,ci;i<=n;i++){
			x=read(),root[i]=root[i-1];
			for(int j=1;j<=pcnt&&prime[j]*prime[j]<=x;j++){
				for(ci=0;(x%prime[j])==0;x/=prime[j])ci++;
				if(ci)modify(root[i],1,pcnt,j,ci);
			}
			if(x!=1)modify(root[i],1,pcnt,idx[x],1);
		}
		for(int i=1,l,r,x,xtcisgay,ci;i<=m;i++){
			l=read(),r=read(),x=read(),xtcisgay=0;
			for(int j=1;j<=pcnt&&prime[j]*prime[j]<=x;j++){
				for(ci=0;(x%prime[j])==0;x/=prime[j])ci++;
				if(ci&&query(root[l-1],root[r],1,pcnt,j)<ci)
					{xtcisgay=1;break;}
			}
			if(xtcisgay){puts("No");continue;}
			else {
				if(x!=1)if(query(root[l-1],root[r],1,pcnt,idx[x])<1)
					{puts("No");continue;}
				puts("Yes");
			}
		}
	}
	return 0;
}
