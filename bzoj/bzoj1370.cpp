#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,fa[2005],a[2005],ans;
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
	n=read(),m=read();char ss[2];
	for(int i=1;i<=2*n;i++)fa[i]=i;
	for(int i=1,u,v;i<=m;i++){
		scanf("%s", ss);u=read(),v=read();
		if(ss[0]=='F')fa[find(u)]=find(v);
		else fa[find(u)]=find(v+n),fa[find(v)]=find(u+n);
	}
	for(int i=1;i<=n;i++)a[i]=find(i);
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++)if(a[i]!=a[i-1])ans++;
	printf("%d\n", ans);
	return 0;
}
