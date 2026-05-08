#include<bits/stdc++.h>
#define _ 1000005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,all,a[_],c[_],mx;//n,m,当前有多少段颜色,初始颜色,代表颜色. 
int fst[_],lst[_],nxt[_],cnt[_];
void merge(int x,int y){
	if(cnt[c[x]]>cnt[c[y]])c[x]^=c[y]^=c[x]^=c[y];
	x=c[x],y=c[y];if(x==y)return;if(!cnt[x])return;
	for(int i=fst[x];i;i=nxt[i])
		all=all-(a[i-1]==y)-(a[i+1]==y);
	for(int i=fst[x];i;i=nxt[i])a[i]=y;
	cnt[y]+=cnt[x],nxt[lst[x]]=fst[y],fst[y]=fst[x];
	cnt[x]=fst[x]=lst[x]=0;
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)
		a[i]=read(),all+=(a[i]!=a[i-1]);
	for(int i=n;i>=1;i--){
		mx=max(mx,a[i]),cnt[a[i]]++;
		if(!fst[a[i]])lst[a[i]]=i;
		nxt[i]=fst[a[i]],fst[a[i]]=i;
	}
	for(int i=1;i<=mx;i++)c[i]=i;
	for(int op,x,y;m--;){
		op=read();
		if(op==2)printf("%d\n", all);
		else x=read(),y=read(),merge(x,y);
	}
	return 0;
}
/*
4 3
1 2 2 1
2
1 2 1
2
*/
