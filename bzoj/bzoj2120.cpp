#include<bits/stdc++.h>
#define db double
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[10005],block,bnum;
int pre[10005],lst[1000005],belong[10005];
int l[105],r[105],bpre[10005];
void modify(int po,int v){
	for(int i=1;i<=n;i++)lst[a[i]]=0;a[po]=v;
	for(int i=1;i<=n;i++)
		bpre[i]=pre[i]=lst[a[i]],lst[a[i]]=i;
	for(int i=1;i<=bnum;i++)
		sort(bpre+l[i],bpre+1+r[i]);
}
int query(int x,int y){
	int ret=0;if(belong[x]==belong[y])
		for(int i=x;i<=y;i++)ret+=(pre[i]<x);
	else {
		for(int i=x;i<=r[belong[x]];i++)ret+=(pre[i]<x);
		for(int i=l[belong[y]];i<=y;i++)ret+=(pre[i]<x);
		for(int i=belong[x]+1;i<belong[y];i++)
			ret+=lower_bound(bpre+l[i],bpre+1+r[i],x)-bpre-l[i];
	}
	return ret;
}
int main(){
	n=read(),m=read();char s[10];
	for(int i=1;i<=n;i++)a[i]=read();
	block=sqrt(n),bnum=(n-1)/block+1;
	for(int i=1;i<=n;i++){
		belong[i]=(i-1)/block+1;
		bpre[i]=pre[i]=lst[a[i]],lst[a[i]]=i;
	}
	for(int i=1;i<=bnum;i++){
		l[i]=(i-1)*block+1;
		r[i]=min(n,i*block);
		sort(bpre+l[i],bpre+1+r[i]);
	}
	for(int x,y;m--;){
		scanf("%s", s),x=read(),y=read();
		if(s[0]=='R')modify(x,y);
		else printf("%d\n", query(x,y));
	}
	return 0;
}
