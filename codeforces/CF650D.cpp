#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void Max(int &x,int y){x=x>y?x:y;}
inline void Min(int &x,int y){x=x<y?x:y;}
int n,m,h[400005];
struct query{
	int po,v;
}q[400005];
int head[400005],eot;
struct edge{
	int tid,tv,nxt;
}e[400005];
void add(int u,int vid,int vv){
	e[++eot]=(edge){vid,vv,head[u]};head[u]=eot;
}
int lsh[800005],lxs;
int lisl[400005],lisr[400005],len[400005],Len,Lis_Len;
int B_S_L(int v){
	int l=0,r=Len+1,mid;
	for(mid=(l+r)>>1;l+1<r;mid=(l+r)>>1)
		len[mid]<v?l=mid:r=mid;return l;
}
int B_S_R(int v){
	int l=0,r=Len+1,mid;
	for(mid=(l+r)>>1;l+1<r;mid=(l+r)>>1)
		len[mid]>v?l=mid:r=mid;return l;
}
int po[400005],cnt[400005];
namespace BIT{
	int cl[800005],cr[800005],ansl[400005],ansr[400005];
	void addl(int x,int v){for(;x<=lxs;x+=(x&-x))Max(cl[x],v);}
	void addr(int x,int v){for(;x;x-=(x&-x))Max(cr[x],v);}
	int askl(int x){int R=0;for(;x;x-=(x&-x))Max(R,cl[x]);return R;}
	int askr(int x){int R=0;for(;x<=lxs;x+=(x&-x))Max(R,cr[x]);return R;}
}
using namespace BIT;
int main(){
	n=read(),m=read(),lxs=n,lsh[n+m+1]=0;
	for(int i=1;i<=n;i++)lsh[i]=h[i]=read();
	for(int i=1;i<=m;i++){
		q[i].po=read(),q[i].v=read();
		add(q[i].po,i,q[i].v),lsh[++lxs]=q[i].v;
	}
	lxs++,lsh[++lxs]=2000000000;
	sort(lsh+1,lsh+1+lxs);
	lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
	len[Len=0]=0;
	for(int i=1;i<=n;i++){
		lisl[i]=B_S_L(h[i])+1;
		if(Len<lisl[i])len[++Len]=h[i];else
		len[lisl[i]]=min(len[lisl[i]],h[i]);
	}
	len[Len=0]=2000000000;
	for(int i=n;i>=1;i--){
		lisr[i]=B_S_R(h[i])+1;
		if(Len<lisr[i])len[++Len]=h[i];else
		len[lisr[i]]=max(len[lisr[i]],h[i]);
	}
	Lis_Len=Len;
	for(int i=1;i<=n;i++){
		if(lisl[i]+lisr[i]!=Lis_Len+1)po[i]=0;
		else po[i]=lisl[i],cnt[po[i]]++;
	}
	for(int i=1;i<=n;i++)
		h[i]=lower_bound(lsh+1,lsh+1+lxs,h[i])-lsh;
	for(int x=1;x<=n;x++)for(int i=head[x];i;i=e[i].nxt)
		e[i].tv=lower_bound(lsh+1,lsh+1+lxs,e[i].tv)-lsh;
	for(int x=1;x<=n;x++){
		for(int i=head[x];i;i=e[i].nxt)
			ansl[e[i].tid]=askl(e[i].tv-1);
		addl(h[x],lisl[x]);
	}
	for(int x=n;x>=1;x--){
		for(int i=head[x];i;i=e[i].nxt)
			ansr[e[i].tid]=askr(e[i].tv+1);
		addr(h[x],lisr[x]);
	}
	for(int i=1,ans;i<=m;i++){
		ans=Lis_Len-(cnt[po[q[i].po]]==1);
		Max(ans,ansl[i]+ansr[i]+1);
		printf("%d\n", ans);
	}
	return 0;
}
