#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void Max(int &x,int y){x=x>y?x:y;}
inline void Min(int &x,int y){x=x<y?x:y;}
int n,a[200005],c[2000005],ans;
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	sort(a+1,a+1+n);
	n=unique(a+1,a+1+n)-a-1;
	a[n+1]=2000000;
	for(int i=1,j=a[1]+1;i<=n;i++)
		for(;j<=a[i+1];j++)c[j]=a[i];
	for(int i=1;i<=n;i++)
		for(int j=a[i]<<1;j<=2000000;j+=a[i])
			Max(ans,c[j]%a[i]);
	printf("%d\n", ans);
	return 0;
}
