#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,nn,lg[30],dp[500][26],f[3000005];
char ss[500];
int main(){
	int T=read();
	lg[0]=1;for(int i=1;i<=25;i++)lg[i]=lg[i-1]*2;
	while(T--){
		n=read(),scanf("%s", ss+1),nn=strlen(ss+1);
		if(n>=22){puts("NO");continue;}
		for(int i=0;i<n;i++)dp[nn][i]=dp[nn+1][i]=nn+1;
		for(int i=nn;i;i--){
			for(int j=0;j<n;j++)dp[i-1][j]=dp[i][j];
			dp[i-1][ss[i]-'a']=i;
		}
		for(int i=1;i<lg[n];i++){
			int j=f[i]=0;
			for(;lg[j]<=i;j++)if(i&lg[j])
				f[i]=max(f[i],dp[f[i^lg[j]]][j]); 
		}
		if(f[lg[n]-1]<=nn)puts("YES");else puts("NO");
	}
	return 0;
}
/*
2
2
bbaa
2
aba
*/
