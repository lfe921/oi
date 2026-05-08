#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[200005],b[200005];
int c[400005],f[400005],ans[200005],top;
bool is(int l,int r){
	return f[l+r-1]>=((r-l)>>1)+1;
}
int main(){
	n=read(),m=read();int N=n<<1;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<n;i++)b[i]=a[i+1]-a[i];
	b[n]=a[1]-a[n]+m,b[n]=b[n]<m?b[n]:b[n]-m;
	for(int i=1;i<=n;i++)c[(i<<1)-1]=b[i];
	for(int i=1,po,mx=0;i<N;i++){
		if(i<mx)f[i]=min(mx-i,f[(po<<1)-i]);
		while(i-f[i]>=0&&i+f[i]<=N&&c[i-f[i]]==c[i+f[i]])f[i]++;
		i+f[i]>mx?mx=i+f[i],po=i:0;
	}
	for(int i=1;i<N;i++)f[i]>>=1;
	for(int i=1;i<n;i++)
		if(is(1,i)&&is(i+1,n))ans[++top]=(a[1]+a[i+1])%m;
	if(is(1,n))ans[++top]=(a[1]+a[1])%m;
	sort(ans+1,ans+1+top);printf("%d\n", top);
	for(int i=1;i<=top;i++)printf("%d%c", ans[i], i==top?'\n':' ');
	return 0;
}
