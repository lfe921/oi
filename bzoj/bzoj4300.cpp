#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[1000005],ans,f[31];//f[i]表示第i位不为0的当前的长度最大值. 
int main(){
	n=read();for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,now=1,j;i<=n;i++,now=1){
		for(j=0;j<=30;j++)if((a[i]&(1<<j))!=0)now=max(f[j]+1,now);
		for(j=0;j<=30;j++)if((a[i]&(1<<j))!=0)f[j]=max(f[j], now);
	}
	for(int i=0;i<=30;i++)ans=max(ans,f[i]);
	return printf("%d\n", ans),0;
}
/*
3
1 2 3
*/
