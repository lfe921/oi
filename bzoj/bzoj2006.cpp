/*首先考虑如果k=1的时候如何来做。当k=1时，也就是只选出来一个最大值就可以了. 
我们可以枚举区间的起点，每一个起点对应的一个区间长度合法的区间，从这段区间里找出来一个前缀和最大的然后减去起点的就可以了. 
但是如果k>1的话，我们不能只找一个最大的。那么可以考虑维护一个大根堆，每次弹出堆中最大的元素来，弹k次. 
还是像k=1时那样，每次找出来一个最大值，然后压到堆里。每次从堆中弹出一个最大的，这个最大的还记录的一些信息: 
起点head，合法区间的lr，以及取最大值的位置loc, 
那么找出这个最大值之后计入答案，然后再将同样是head为起点，[l,loc-1]和[loc+1,r]的最大值压入堆。这样就贪心地找出了前k大的. 
时间复杂度O(klogn). */
#include<bits/stdc++.h>
#define _ 500005
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k,l,r,a[_],s[_];
struct hp{
	int val,loc,l,r,head;
	bool operator < (const hp &a) const {return val<a.val;}
}st[_][20];
priority_queue<hp> q;
ll ans;
void init(){
	for(int i=1;i<=n;i++)
		st[i][0].val=s[i],st[i][0].loc=i;
	for(int i=1;i<=18;i++)
		for(int j=1;j<=n;j++)if(j+(1<<i)-1<=n){
			if(st[j][i-1].val>=st[j+(1<<(i-1))][i-1].val)st[j][i]=st[j][i-1];
			else st[j][i]=st[j+(1<<(i-1))][i-1];
		}
}
hp query(int l,int r){
	int k=log2(r-l+1);
	if(st[l][k].val>=st[r-(1<<k)+1][k].val)return st[l][k];
	else return st[r-(1<<k)+1][k];
}
void add(int l,int r,int head){
	if(l>r)return;
	hp now=query(l,r);
	now.val-=s[head-1];
	now.l=l,now.r=r,now.head=head;
	q.push(now);
}
int main(){
	n=read(),k=read(),l=read(),r=read();
	for(int i=1;i<=n;i++)
		a[i]=read(),s[i]=s[i-1]+a[i];
	init();
	for(int i=1;i+l-1<=n;i++)
		add(min(n,i+l-1),min(n,i+r-1),i);
	for(hp now;k--;){
		now=q.top();q.pop();
		ans+=(ll)now.val;
		add(now.l,now.loc-1,now.head);
		add(now.loc+1,now.r,now.head);
	}
	printf("%lld\n", ans);
	return 0;
}
/*
4 3 2 3
3
2
-6
8
*/
