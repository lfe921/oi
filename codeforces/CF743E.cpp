#include<bits/stdc++.h>
#define ll long long
#define inf 1000000000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void Max(int &x,const int &y) {x=(x>y?x:y);}
const int S=1<<8;
int n,a[1005],po[8][1005],c[8][1005],f[1005][S],ans;
int getp(int x,int len){
	int p=c[a[x]][x]+len-1;
	return po[a[x]][0]<p?-1:po[a[x]][p];
}
int check(int mid){
	memset(f,0,sizeof(f));
	for(int i=1,p;i<=n;i++){
		p=getp(i,mid);if(~p)Max(f[p][1<<a[i]],f[i-1][0]+mid);
		p=getp(i,mid+1);if(~p)Max(f[p][1<<a[i]],f[i-1][0]+mid+1);
		for(int j=1;j<S;j++)if(f[i-1][j]){
			Max(f[i][j],f[i-1][j]);if(j&(1<<a[i]))continue;
			p=getp(i,mid);if(~p)Max(f[p][j|(1<<a[i])],f[i-1][j]+mid);
			p=getp(i,mid+1);if(~p)Max(f[p][j|(1<<a[i])],f[i-1][j]+mid+1);
		}
	}
	Max(ans,f[n][S-1]);return f[n][S-1];
}
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		a[i]=read()-1;
		po[a[i]][++po[a[i]][0]]=i;
		c[a[i]][i]=po[a[i]][0];
	}
	for(int i=0;i<8;i++)ans+=(!!po[i][0]);
	int l=1,r=n>>3,mid;
	for(int i=1;i<S;i++)f[0][i]=-inf;
	for(mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
		check(mid)?l=mid+1:r=mid-1;
	printf("%d\n", ans);
	return 0;
}
