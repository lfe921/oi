#include<iostream>
#include<cstdio>
#define mod 100000000
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int m,n,ans,ed,t[13],mp[13],f[13][4096];
//f[i][S] 表示第i行, 状态是S的时候的方案数. 
int main() {
	for(int i=1; i<=12; i++)t[i]=1<<(i-1);
	m=read(),n=read();
	for(int i=1; i<=m; i++){
		for(int j=1; j<=n; j++) {
			int x=read();
			(mp[i]<<=1)+=x;
		}
	}
	ed=(1<<n)-1;
	for(int i=0; i<=ed; i++) 
		if((i&(i>>1))==0&&(i|mp[1])==mp[1])
			f[1][i]=1;
	for(int i=2; i<=m; i++){
		for(int j=0; j<=ed; j++) {
			if(f[i-1][j]){
				for(int k=0; k<=ed; k++) {
					if((j&k)==0&&(k|mp[i])==mp[i]&&(k&(k>>1))==0)
						f[i][k]=(f[i][k]+f[i-1][j])%mod;
				}
			}
		}
	}
	for(int i=0; i<=ed; i++)
		ans=(ans+f[m][i])%mod;
	printf("%d\n", ans);
	return 0;
}
