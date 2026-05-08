#include<bits/stdc++.h>
#define _ 1000005
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10LL+ch-'0';
	return x*f;
}
int n,m,fa[_],val[_],alive[_],dis[_],t1,t2;
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
struct zps{int ls,rs;}a[_];//×óÆ«Ê÷.  
bool MK(){
	char ch;for(;ch!='M'&&ch!='K';ch=getchar());
	return ch=='M';
}
int merge(int x,int y){
	if(!x||!y)return x+y;
	if(val[x]>val[y])swap(x,y);
	a[x].rs=merge(a[x].rs,y);
	if(dis[a[x].ls]<dis[a[x].rs])swap(a[x].ls,a[x].rs);
	dis[x]=dis[a[x].rs]+1;return x;
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)
		val[i]=read(),fa[i]=i,dis[i]=0,alive[i]=1;
	m=read();
	while(m--){
		if(MK()){
			t1=read(),t2=read();
			if(!alive[t1]||!alive[t2])continue;
			t1=find(t1),t2=find(t2);
			if(t1!=t2)fa[t1]=fa[t2]=merge(fa[t1],fa[t2]);
		}
		else {
			t1=read();
			if(!alive[t1]){puts("0");continue;}
			t1=find(t1),alive[t1]=0;
			fa[t1]=merge(a[t1].ls,a[t1].rs);
			fa[fa[t1]]=fa[t1];
			printf("%d\n", val[t1]);
		}
	}
	return 0;
}
