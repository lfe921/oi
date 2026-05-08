//数从小到大加入，所以以每个数结尾的最大长度等于位置在它前面的数的长度的最大值+1.
//法一:treap无脑模拟插入操作.
//法二:倒过来做，从最后开始一个个删，用树状数组维护，求序列的前缀第k大.
#include<bits/stdc++.h>
#define _ 100005
#define lbt(x) (x&(-x))
using namespace std;
inline int read() {
	int x=0,f=1;
	char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,c[_];
void modify(int x,int v){for(;x<=n;x+=lbt(x))c[x]+=v;}
void Max(int x,int v){for(;x<=n;x+=lbt(x))c[x]=max(c[x],v);}
int kth(int k){
	int cnt=0,ans=0;
	for(int i=17;i>=0;i--){
		ans+=(1<<i);
		if(ans>=n||cnt+c[ans]>=k)ans-=(1<<i);
		else cnt+=c[ans];
	}
	return ans+1;
}
int getmx(int x){int ret=0;for(;x;x-=lbt(x))ret=max(ret,c[x]);return ret;}
int a[_],b[_],ans[_];
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		a[i]=read(),c[i]++;
		if(i+lbt(i)<=n)c[i+lbt(i)]+=c[i];
	}
	for(int i=n,tmp;i;i--,modify(tmp,-1))
		tmp=kth(a[i]+1),b[tmp]=i;
	memset(c,0,sizeof(c));
	for(int i=1;i<=n;Max(b[i],ans[b[i]]),i++)
		ans[b[i]]=getmx(b[i])+1;
	for(int i=1;i<=n;i++,ans[i]=max(ans[i],ans[i-1]))
		printf("%d\n", ans[i]);
	return 0;
}
/*法一.
#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<set>
#include<ctime>
#include<vector>
#include<queue>
#include<algorithm>
#include<map>
#include<cmath>
#define eps 1e-8
#define inf 1000000000
#define rad 100000000
#define pa pair<int,int>
#define ll long long
using namespace std;
int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
int n,cnt,root,now,mx;
int mn[100005],ans[100005];
int v[100005],size[100005],rnd[100005],l[100005],r[100005];
void update(int x)
{
	size[x]=size[l[x]]+size[r[x]]+1;
}
void rturn(int &k)
{
	int t=l[k];l[k]=r[t];r[t]=k;update(k);update(t);k=t;
}
void lturn(int &k)
{
	int t=r[k];r[k]=l[t];l[t]=k;update(k);update(t);k=t;
}
void insert(int &x,int rank)
{
	if(!x)
	{
		x=++cnt;
		rnd[x]=rand();size[x]=1;
		return;
	}
	size[x]++;
	if(size[l[x]]<rank)
	{
		insert(r[x],rank-size[l[x]]-1);
		if(rnd[r[x]]<rnd[x])lturn(x);
	}
	else
	{
		insert(l[x],rank);
		if(rnd[l[x]]<rnd[x])rturn(x);
	}
}
void dfs(int x)
{
	if(!x)return;
	dfs(l[x]);
	v[++now]=x;
	dfs(r[x]);
}
void solve()
{
	memset(mn,127,sizeof(mn));
	mn[0]=-inf;
	for(int i=1;i<=n;i++)
	{
		int t=upper_bound(mn,mn+mx+1,v[i])-mn;
		if(mn[t-1]<=v[i])
		{
			mn[t]=min(mn[t],v[i]);
			ans[v[i]]=t;
			mx=max(t,mx);
		}
	}
}
int main()
{
	n=read();
	for(int i=1;i<=n;i++)
	{
		int x=read();
		insert(root,x);
	}
	dfs(root);
	solve();
	for(int i=1;i<=n;i++)
	{
		ans[i]=max(ans[i-1],ans[i]);
		printf("%d\n",ans[i]);
	}
	return 0;
}
*/
