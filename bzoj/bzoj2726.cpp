/*
用f[i]表示做完前i个任务的最小费用，但是做完当前任务的时间对后面的任务也会造成影响，所以我们提前应计算费用，不难列出方程: 
设st表示T的前缀和，sf表示F的前缀和，所以有：f[i]=min{f[j]+(st[i]-st[j]+S)*(sf[n]-sf[j])}. 
移个项显然就变成了斜率优化的形式。不过坑的地方是，T可能是负数，所以斜率不是单调的，所以用cdq分治即可. 
*/
#include<bits/stdc++.h>
#define ll long long
#define x sf
#define k st
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,t[300005],f[300005];ll s;
struct Point{
	int id,st,sf;
	ll dp,y;//st为k,sf为x. 
}p[300005],fz[300005];//分治时要用的数组. 
bool cmp(const Point &A,const Point &B){return A.st>B.st;}
long double xie(int l,int r){
	if(p[l].sf==p[r].sf)return p[r].y>=p[l].y?(1e20):(-1e20);
	return (long double)(p[r].y-p[l].y)/(p[r].sf-p[l].sf);
}
int q[300005];
void cdq(int l,int r){
	if(l==r){
		p[l].y=(ll)p[l].sf*(p[l].st-s)-p[l].dp;
		return;
	}
	int mid=(l+r)>>1,tp1=l,tp2=mid+1;
	for(int i=l;i<=r;i++){
		if(p[i].id<=mid)fz[tp1++]=p[i];
		else fz[tp2++]=p[i];
	}
	for(int i=l;i<=r;i++)p[i]=fz[i];
	cdq(l,mid);
	int hd=1,tl=0;
	for(int i=l;i<=mid;i++){
		while(hd<tl&&xie(q[tl],i)>=xie(q[tl-1],q[tl]))tl--;
		q[++tl]=i;
	}
	for(int i=mid+1;i<=r;i++){
		while(hd<tl&&xie(q[hd],q[hd+1])>=p[i].st)hd++;
		p[i].dp=min(p[i].dp,p[q[hd]].dp+p[q[hd]].sf*(p[i].st-p[q[hd]].st+s));
	}
	cdq(mid+1,r);
	tp1=l,tp2=mid+1;
	for(int i=l;i<=r;i++){
		if(tp1<=mid&&(tp2>r||p[tp1].sf<p[tp2].sf))fz[i]=p[tp1++];
		else fz[i]=p[tp2++];
	}
	for(int i=l;i<=r;i++)p[i]=fz[i];
}
bool back(Point A,Point B){return A.id<B.id;}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),s=read();
	for(int i=1;i<=n;i++)t[i]=read(),f[i]=read();
	for(int i=1;i<=n;i++)
		p[i].id=i,p[i].st=p[i-1].st+t[i];
	for(int i=n;i>=1;i--)p[i-1].sf=f[i]+p[i].sf;
	for(int i=1;i<=n;i++)
		p[i].dp=p[0].sf*(p[i].st+s);
	sort(p+1,p+1+n,cmp);
	cdq(1,n);
	sort(p+1,p+1+n,back);
	printf("%lld\n", p[n].dp);
	return 0;
}
