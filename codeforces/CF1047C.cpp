#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
int n,a[300005],pri[5005],num[15000005],pcnt,ans=1;
bool nop[5005];
void init(){
	for(int i=2,mx=5000;i<=mx;i++){
		if(!nop[i])pri[++pcnt]=i;
		for(int j=1;j<=pcnt&&i*pri[j]<=mx;j++)
			{nop[i*pri[j]]=1;if(i%pri[j]==0)break;}
	}
}
int main(){
	init(),n=read();bool f=0;int g=0;
	for(int i=1;i<=n;i++)
		a[i]=read(),g=gcd(g,a[i]);
	for(int i=1;i<=n;i++)a[i]/=g;
	for(int i=1;i<=n;i++)f|=(a[i]!=1);
	if(!f)return puts("-1"),0;
	for(int i=1,x=a[i];i<=n;i++,x=a[i]){
		for(int j=1;pri[j]*pri[j]<=x;j++)
			if(x%pri[j]==0)for(num[pri[j]]++;x%pri[j]==0;x/=pri[j]);
		if(x!=1)num[x]++;
	}
	for(int i=2;i<=15000000;i++)
		ans=max(ans,num[i]);
	printf("%d\n", n-ans);
	return 0;
}
