#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[100005],b[100005],ans=2;
#include<map>
map<int,int> mp1,mp2;
int main(){
	n=read(),read();
	for(int i=1;i<=n;i++)a[i]=read();
	m=read(),read();
	for(int i=1;i<=m;i++)b[i]=read();
	for(int i=0;i<30;i++){
		int mod=1<<(i+1),t=1<<i;mp1.clear(),mp2.clear();
		for(int j=1;j<=n;j++)mp1[a[j]%mod]++;
		for(int j=1;j<=m;j++)mp2[b[j]%mod]++;
		for(int j=1;j<=n;j++)
			ans=max(ans,mp1[a[j]%mod]+mp2[(a[j]+t)%mod]);
		for(int j=1;j<=m;j++)
			ans=max(ans,mp2[b[j]%mod]+mp1[(b[j]+t)%mod]);
	}
	printf("%d\n", ans);
	return 0;
}
