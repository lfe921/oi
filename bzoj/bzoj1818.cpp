//其实黑点的增长只会发生在第一秒. 

/*
我们只需求出有多少个整点满足上下左右都存在黑点. 
然后先离散化横坐标,将横纵坐标相等的点看做竖线和横线，也就是分别按照点的x,y排序得到所有的线段. 
然后对所有线段进行排序,从下往上扫描,用树状数组维护区间和. 
如果碰到一条竖线下端点,将树状数组中其横坐标位置的值+1. 
碰到一条横线,就询问左端点到右端点并加入答案. 
如果碰到一条竖线上端点,将树状数组中其横坐标位置的值-1. 
想完这些我们可以发现,对于一条竖线段,我们可以把它的俩个端点分开和横线一起存入结构体,这样同时可以解决排序的问题. 
对线段进行排序时,如果y相同,上端点要在最前,下端点在最后. 
*/
#include<bits/stdc++.h>
#define maxn 100005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,t[maxn],lsh[maxn],lot,ans;
struct node{
	int x,y;
	void in(){x=read(),y=read();}
}a[maxn];
bool cmp1(node A,node B){
	return A.x==B.x?A.y<B.y:A.x<B.x;
}
bool cmp2(node A,node B){
	return A.y==B.y?A.x<B.x:A.y<B.y;
}
struct line{
	int hs,a,b,c;//横/竖,a,b,same 
}li[maxn*10];
bool cmp(line A,line B){
	return A.b==B.b?A.hs<B.hs:A.b<B.b;
}
int B_S(int x){
	int l=1,r=n,mid=(l+r)>>1;
	for(;l<=r;mid=(l+r)>>1){
		if(lsh[mid]<x)l=mid+1;
		else if(lsh[mid]>x)r=mid-1;
		else return mid;
	}return mid;
}
void add(int hs,int l,int r,int t){//0横线,1竖线. 
	if(hs==0)li[++lot]=(line){0,B_S(l),t,B_S(r)};
	else {
		li[++lot]=(line){1,B_S(t),l,0};
		li[++lot]=(line){-1,B_S(t),r,0};
	}
}
int lowbit(int x){return (x&(-x));}
void mdfy(int x,int val){
	for(;x<=n;x+=lowbit(x))t[x]+=val;
}
int qry(int x){
	int ret=0;
	for(;x;x-=lowbit(x))ret+=t[x];
	return ret;
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i].in(),lsh[i]=a[i].x;
	sort(lsh+1,lsh+1+n);
	sort(a+1,a+1+n,cmp1);
	for(int i=2;i<=n;i++)if(a[i].x==a[i-1].x)
		add(1,a[i-1].y,a[i].y,a[i].x);
	sort(a+1,a+1+n,cmp2);
	for(int i=2;i<=n;i++)if(a[i].y==a[i-1].y)
		add(0,a[i-1].x,a[i].x,a[i].y);
	sort(li+1,li+1+lot,cmp);
	for(int i=1;i<=lot;i++){
		if(!li[i].hs)ans+=qry(li[i].c-1)-qry(li[i].a);
		else mdfy(li[i].a,li[i].hs);
	}
	printf("%d\n", ans+n);
	return 0;
}
/*
4
0 2
2 0
-2 0
0 -2
*/
