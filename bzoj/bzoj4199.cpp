#include<bits/stdc++.h>
#define maxn 300005
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
vector<int> e[maxn];
int n,s[maxn],a[maxn],fa[maxn],mn[maxn],mx[maxn],siz[maxn];
ll tot,del,ans1[maxn],ans2[maxn];
char c[maxn];
int wa[maxn],wb[maxn],wv[maxn],cnt[maxn];
int sa[maxn],height[maxn],rank[maxn];
void getsa(int *r,int n,int m){
	int *x=wa,*y=wb,p;
	rep(i,0,m-1)cnt[i]=0;
	rep(i,0,n-1)cnt[x[i]=r[i]]++;
	rep(i,1,m-1)cnt[i]+=cnt[i-1];
	dep(i,n-1,0)sa[--cnt[x[i]]]=i;
	for(int j=1;j<n;j=j*2){
		p=0;
		rep(i,n-j,n-1)y[p++]=i;
		rep(i,0,n-1)if(sa[i]>=j)y[p++]=sa[i]-j;
		rep(i,0,n-1)wv[i]=x[y[i]];
		rep(i,0,m-1)cnt[i]=0;
		rep(i,0,n-1)cnt[wv[i]]++;
		rep(i,1,m-1)cnt[i]+=cnt[i-1];
		dep(i,n-1,0)sa[--cnt[wv[i]]]=y[i];
		swap(x,y);
		p=1;
		x[sa[0]]=0;
		rep(i,1,n-1)x[sa[i]]=(y[sa[i]]==y[sa[i-1]])&&(y[sa[i]+j]==y[sa[i-1]+j])?p-1:p++;
		if(p>=n)break;
		m=p;
	}
}
void Height(int *x,int n){
	rep(i,1,n)rank[sa[i]]=i;
	int j=0,k=0;
	for(int i=0;i<n;i++){
		for(k?k--:k=0,j=sa[rank[i]-1];x[i+k]==x[j+k];k++);
		height[rank[i]]=k;
	}
}
void init(){
	n=read(),scanf("%s", c);
	rep(i,0,n-1)a[i]=read(),s[i]=c[i]-'a'+1;
	getsa(s,n+1,27),Height(s,n);
	rep(i,2,n)e[height[i]].push_back(i);
	rep(i,1,n)fa[i]=i,siz[i]=1,mn[i]=mx[i]=a[sa[i]];
}
int getfa(int x){return fa[x]==x?fa[x]:fa[x]=getfa(fa[x]);}
void link(int x,int y){
	int fx=getfa(x),fy=getfa(y);
	if(fx==fy)return;else if(fx>fy)swap(fx,fy);
	ll m_x=max((ll)mx[fx]*(ll)mx[fy],(ll)mn[fx]*(ll)mn[fy]);
	if(!tot||m_x>del)del=m_x;
	tot+=(ll)siz[fx]*(ll)siz[fy];
	fa[fy]=fx,siz[fx]+=siz[fy];
	mx[fx]=max(mx[fx],mx[fy]),mn[fx]=min(mn[fx],mn[fy]);
}
int main(){
	init();
	dep(i,n-1,0){
		for(int j=0;j<(signed int)(e[i].size());j++)
			link(e[i][j],e[i][j]-1);
		ans1[i]=tot,ans2[i]=del;
	}
	rep(i,0,n-1)printf("%lld %lld\n", ans1[i], ans2[i]);
	return 0;
}
/*
10
ponoiiipoi
2 1 4 7 4 8 3 6 4 7 
*/
/*
12
abaabaabaaba
1 -2 3 -4 5 -6 7 -8 9 -10 11 -12 
*/
