#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,N,a[100005],po[20005][6],c[100005],R,ans;
void add(int x,int v){for(;x<=N;x+=x&-x)c[x]=max(c[x],v);}
int ask(int x){for(R=0;x;x-=x&-x)R=max(R,c[x]);return R;}
int main() {
	n=read(),N=n+(n<<2);
	for(int i=1;i<=N;i++)a[i]=read();
	for(int i=1,x;i<=N;i++)x=read(),po[x][++po[x][0]]=i;
	for(int i=1;i<=N;i++)for(int j=5,x;j>0;j--)
		x=ask(po[a[i]][j]-1)+1,ans=max(ans,x),add(po[a[i]][j],x);
	printf("%d\n", ans);
	return 0;
}
