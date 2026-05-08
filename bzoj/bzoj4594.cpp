#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline bool updmn(int &x,int y){return x>y?x=y,1:0;}
struct edge{
	int u,v;
	void Read(){u=read(),v=read();if(u>v)u^=v^=u^=v;}
	inline bool operator < (const edge &B) const {return u==B.u?v<B.v:u<B.u;}
}e[100005];
int mned[100005];bool vis[100005];
bool cdq(int n,int l,int r){
	if(n==1)return l==r+1;if(l>r)return 0;
	for(int i=0;i<n;i++)mned[i]=200000;
	for(int i=l;i<=r;i++){
		if(mned[e[i].v]==e[i].u)return 0;
		updmn(mned[e[i].v],e[i].u);
	}
	vis[0]=!mned[0];int po=0;for(int i=1;i<n;i++)
		vis[i]=(!mned[i])||(vis[i-1]&&mned[i]==mned[i-1]+1);
	for(int i=1,f=1;i<=(n>>1);i++,f=1){
		for(int j=(i<<1)-1;j<n;j+=i)
			f&=vis[j]&&mned[j]==i-1;
		if(f){po=i;goto find;}
	}
	return 0;find:;
	int po2=l,po1=l;
	for(int i=l;i<=r;i++){
		if(e[i].u<po&&e[i].v<po)e[po2++]=e[i],po1=po2;
		else if(e[i].u>=po&&e[i].v>=po)
			e[po2++]=(edge){e[i].u-po,e[i].v-po};
	}
	return cdq(po,l,po1-1)&cdq(n-po,po1,po2-1);
}
int main(){
	for(int T=read(),n,m;T--;puts(cdq(n,1,m)?"YES":"NO")){
		n=read(),m=read();
		for(int i=1;i<=m;i++)e[i].Read();sort(e+1,e+1+m);
	}
	return 0;
}
