#include<bits/stdc++.h>
#define ll long long
#define inf 1000000000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[40005],lsh[40005],lxs;
int lp[205],rp[205],block,bnum,bl[40005];
int _cnt[40005],ans[205][205],c[205][205];
int cnt[205][40005];
void init(int po){
	for(int i=lp[po],id=0;i<=n;i++){
		_cnt[a[i]]++,id=(_cnt[a[i]]>_cnt[id]||(_cnt[a[i]]==_cnt[id]&&a[i]<id))?a[i]:id;
		ans[po][bl[i]]=id,c[po][bl[i]]=_cnt[id];
	}
	for(int i=1;i<=lxs;i++)_cnt[i]=0;
}
void upd(int &ret,int &Cnt,int tmp,int tcnt){
	if(tcnt>Cnt||(tcnt==Cnt&&tmp<ret))ret=tmp,Cnt=tcnt;
}
int query(int l,int r){
	int ret=ans[bl[l]+1][bl[r]-1],Cnt=c[bl[l]+1][bl[r]-1];
	if(bl[l]==bl[r]){
		for(int i=l;i<=r;i++)_cnt[a[i]]++;
		for(int i=l;i<=r;i++)upd(ret,Cnt,a[i],_cnt[a[i]]);
		for(int i=l;i<=r;i++)_cnt[a[i]]--;
	}
	else {
		for(int i=l;i<=rp[bl[l]];i++)_cnt[a[i]]++;for(int i=lp[bl[r]];i<=r;i++)_cnt[a[i]]++;
		for(int i=l;i<=rp[bl[l]];i++)upd(ret,Cnt,a[i],_cnt[a[i]]+cnt[bl[r]-1][a[i]]-cnt[bl[l]][a[i]]);
		for(int i=lp[bl[r]];i<=r;i++)upd(ret,Cnt,a[i],_cnt[a[i]]+cnt[bl[r]-1][a[i]]-cnt[bl[l]][a[i]]);
		for(int i=l;i<=rp[bl[l]];i++)_cnt[a[i]]--;for(int i=lp[bl[r]];i<=r;i++)_cnt[a[i]]--;
	}
	return ret;
}
int main(){
	n=read(),m=read();
	block=sqrt(n),bnum=(n-1)/block+1;
	for(int i=1;i<=n;rp[bl[i]]=i,i++){
		lsh[i]=a[i]=read(),bl[i]=(i-1)/block+1;
		lp[bl[i]]=(lp[bl[i]]?lp[bl[i]]:i);
	}
	sort(lsh+1,lsh+1+n);
	lxs=unique(lsh+1,lsh+1+n)-lsh-1;
	for(int i=1;i<=n;i++)
		a[i]=lower_bound(lsh+1,lsh+1+lxs,a[i])-lsh;
	for(int i=1;i<=bnum;i++)init(i);
	for(int i=1;i<=n;i++)cnt[bl[i]][a[i]]++;
	for(int i=2;i<=bnum;i++)
		for(int j=1;j<=lxs;j++)cnt[i][j]+=cnt[i-1][j];
	for(int i=1,l,r,ans=0;i<=m;i++){
		l=read(),r=read(),l=(l+ans-1)%n+1,r=(r+ans-1)%n+1;
		if(l>r)l^=r^=l^=r;printf("%d\n", ans=lsh[query(l,r)]);
	}
	return 0;
}
