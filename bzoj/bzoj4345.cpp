#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k,a[1000005],b[1000005];
ll f[1000005];
#define pii pair<ll,int>
priority_queue<pii,vector<pii >,greater<pii > > q;
#define MP make_pair
int mn[4000005],num;
#define lid id<<1
#define rid lid|1
void build(int id,int l,int r){
	if(l==r){mn[id]=a[l];return;}
	int mid=(l+r)>>1;build(lid,l,mid);
	build(rid,mid+1,r);mn[id]=min(mn[lid],mn[rid]);
}
int ask(int id,int l,int r,int ql,int qr,ll v){
	if(l==r)return mn[id]<=v?l:0;int mid=(l+r)>>1;
	if(l==ql&&r==qr){
		if(mn[id]>v)return 0;
		if(mn[lid]<=v)return ask(lid,l,mid,ql,mid,v);
		else return ask(rid,mid+1,r,mid+1,qr,v);
	}
	else if(qr<=mid)return ask(lid,l,mid,ql,qr,v);
	else if(ql>mid)return ask(rid,mid+1,r,ql,qr,v);
	else {
		int ret=ask(lid,l,mid,ql,mid,v);
		return ret?ret:ask(rid,mid+1,r,mid+1,qr,v);
	}
}
int Q[1000005],top;
void dfs(int numb,ll val){
	if(!val){
		num--;if(!num){
			for(int i=1;i<=top;i++)
				printf("%d ", Q[i]);exit(0);
		}
	}
	else for(;numb<=n;numb++){
		numb=ask(1,1,n,numb,n,val);
		if(!numb)return;Q[++top]=numb;
		dfs(numb+1,val-a[numb]),top--;
	}
}
int main() {
	n=read(),k=read()-1;int i;
	if(!k)return puts("0"),0;
	for(i=1;i<=n;i++)b[i]=a[i]=read();
	sort(b+1,b+1+n);q.push(MP(b[1],i=1));
	for(pii now;i<=k;i++){
		now=q.top(),q.pop(),f[i]=now.first;
		if(now.second<n){
			q.push(MP(now.first+b[now.second+1],now.second+1));
			q.push(MP(now.first-b[now.second]+b[now.second+1],now.second+1));
		}
	}
	for(build(1,1,n),i=k;i&&f[i]==f[k];i--)num++;
	printf("%lld\n", f[k]);dfs(1,f[k]);
	return 0;
}
