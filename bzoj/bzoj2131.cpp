/*
我们对于一个i: 
我们要找f[j]最大的.  
j的范围就是 2ti+pi>=2tj+pj和2ti-pi>=2tj-pj. 
这个就是一个坐标系啊. 
*/
#include<bits/stdc++.h>
#define _ 100005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,w,c[_],x[_],len,ans;
struct pie{int t,p,v,x,y;}p[_];
bool cmp(pie p1,pie p2){return p1.y<p2.y;}
int B_S(int tmp){
	int l=1,r=len,mid=(l+r)>>1;
	for(;l<=r;mid=(l+r)>>1){
		if(x[mid]>tmp)r=mid-1;
		else if(x[mid]<tmp)l=mid+1;
		else return mid;
	}
	return mid;
}
void add(int x,int v){for(;x<=n;x+=(x&(-x)))c[x]=max(c[x],v);}
int ask(int x){int ret=0;for(;x;x-=x&-x)ret=max(ret,c[x]);return ret;}
int main(){
	w=read(),n=read();
	for(int i=1;i<=n;x[i]=p[i].x,i++){
		p[i].t=read(),p[i].p=read(),p[i].v=read();
		p[i].x=p[i].t*2+p[i].p,p[i].y=p[i].t*2-p[i].p;
	}
	sort(p+1,p+1+n,cmp);
	sort(x+1,x+1+n);len=unique(x+1,x+1+n)-x-1;
	for(int i=1;i<=n;i++)p[i].x=B_S(p[i].x);
	for(int i=1;i<=n;i++){
		w=ask(p[i].x)+p[i].v;
		ans=max(ans,w);
		add(p[i].x,w);
	}
	return printf("%d\n", ans),0;
}
