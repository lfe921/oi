#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,block,tot,L[400],R[400],col[100005];
ll mx[400][400];
struct node{
	int x,id;
}a[100005];
bool cmp(const node &A,const node &B) {return A.x<B.x;}
int belong[100005],cnt[400][100005],Cnt[100005];
void init(){
	n=read(),m=read(),block=sqrt(n);
	for(int i=1;i<=n;i++)
		a[i].x=read(),a[i].id=i;
	sort(a+1,a+1+n,cmp),col[a[1].id]=1;
	for(int i=2;i<=n;i++)
		col[a[i].id]=a[i].x==a[i-1].x?col[a[i-1].id]:i;
	tot=(n-1)/block+1;
	for(int i=1;i<=n;i++){
		belong[i]=(i-1)/block+1;
		if(!L[belong[i]])L[belong[i]]=i;
		R[belong[i]]=i;
	}
	for(int i=1;i<=n;i++)cnt[belong[i]][col[i]]++;
	for(int i=2;i<=tot;i++)
		for(int j=1;j<=n;j++)
			cnt[i][j]+=cnt[i-1][j];
	for(int i=1;i<=tot;i++){
		ll tmp=0;memset(Cnt,0,sizeof(Cnt));
		for(int j=L[i];j<=n;j++){
			Cnt[col[j]]++;
			tmp=max(tmp,(ll)Cnt[col[j]]*a[col[j]].x);
			if(j==R[belong[j]])mx[i][belong[j]]=tmp;
		}
	}
}
int q[100005],top;
ll calc(int l,int r){
	ll ret=0;top=0;
	for(int i=l;i<=r;i++){
		if(!Cnt[col[i]])q[++top]=col[i];Cnt[col[i]]++;
		ret=max(ret,(ll)Cnt[col[i]]*a[col[i]].x);
	}
	for(;top;top--)Cnt[q[top]]=0;return ret;
}
int main(){
	init();
	memset(Cnt,0,sizeof(Cnt));
	for(int cas=1,l,r;cas<=m;cas++){
		l=read(),r=read();ll ans=0;
		if(belong[l]==belong[r]){
			printf("%lld\n", calc(l,r));
			continue;
		}
		ans=mx[belong[l]+1][belong[r]-1],top=0;
		for(int i=l;i<=R[belong[l]];i++)if(!Cnt[col[i]])
			q[++top]=col[i],Cnt[col[i]]=cnt[belong[r]-1][col[i]]-cnt[belong[l]][col[i]];
		for(int i=L[belong[r]];i<=r;i++)if(!Cnt[col[i]])
			q[++top]=col[i],Cnt[col[i]]=cnt[belong[r]-1][col[i]]-cnt[belong[l]][col[i]];
		for(int i=l;i<=R[belong[l]];i++)Cnt[col[i]]++;
		for(int i=L[belong[r]];i<=r;i++)Cnt[col[i]]++;
		for(;top;Cnt[q[top--]]=0)
			ans=max(ans,(ll)Cnt[q[top]]*a[q[top]].x);
		printf("%lld\n", ans);
	}
	return 0;
}
