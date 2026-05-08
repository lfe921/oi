/*
首先，我们可以把权值正负相同的连续的一段合并起来。Ans+=（所有正数），块数++.
然后把每一段的绝对值加入到小根堆里面。每次贪心取出最小的来，块数减去 1 直到满足题目要求为止.
为什么这样可以对呢？我们来讨论一下:
1. 如果删去的段是正数， 那么相当于不取这个.
2. 如果删去的段是负数，那么相当于取了这个段合并它左右的两个段.
但是！这样会有一个问题！就是无法考虑连续取5个段及以上的情况，并且无法保证：取了一个数不取相连的两个数（会导致块数不减）.
所以判断一下，每次取段的时候，删去左右两个小段，加上一个大段（他们三个合并的值）即可.
*/
#include<bits/stdc++.h>
#define inf 1000000000
#define maxn 100000+5
#define maxm 500+100
#define eps 1e-10
#define ll long long
#define pa pair<int,int>
#define for0(i,n) for(int i=0;i<=(n);i++)
#define for1(i,n) for(int i=1;i<=(n);i++)
#define for2(i,x,y) for(int i=(x);i<=(y);i++)
#define for3(i,x,y) for(int i=(x);i>=(y);i--)
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9') {if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {x=10*x+ch-'0';ch=getchar();}
	return x*f;
}
int n,k,s,t,ans,a[maxn],b[maxn],l[maxn],r[maxn];
priority_queue<pa,vector<pa>,greater<pa> >q;
int main(){
	t=read(),k=read();
	for1(i,t)a[i]=read();
	while(a[t]<=0)t--;
	s=1;
	while(a[s]<=0)s++;
	for(; s<=t; s++)if((a[s]>0&&a[s-1]>0)||(a[s]<=0&&a[s-1]<=0))b[n]+=a[s];
		else b[++n]=a[s];
	for1(i,n)if(b[i]>0) {
		ans+=b[i];
		k--;
	} else b[i]=-b[i];
	if(k>=0) {
		cout<<ans<<endl;
		return 0;
	}
	for1(i,n)l[i]=i-1,r[i]=i+1,q.push(pa(b[i],i));
	r[n]=0;
	for1(i,abs(k)) {
		while(b[q.top().second]!=q.top().first)q.pop();
		int x=q.top().second;
		q.pop();
		ans-=b[x];
		if(!l[x]) {
			b[r[x]]=inf;
			l[r[x]]=0;
		} else if(!r[x]) {
			b[l[x]]=inf;
			r[l[x]]=0;
		} else {
			b[x]=b[l[x]]+b[r[x]]-b[x];
			b[l[x]]=b[r[x]]=inf;
			r[l[x]=l[l[x]]]=l[r[x]=r[r[x]]]=x;
			q.push(pa(b[x],x));
		}
	}
	cout<<ans<<endl;
	return 0;
}
