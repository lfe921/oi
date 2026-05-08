#include<bits/stdc++.h>
#define mod 10000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
int main(){
	int n=read(),p,q,m=1,ans1=1,ans2=0,tmp;
	for(;n--;m=m*Q_P(p,q)%mod){
		p=read(),q=read();if(p==2)continue;
		tmp=ans1,ans1=(ans1+ans2*(p-1))%mod,ans2=(ans2+tmp*(p-1))%mod;
	}
	ans1--;if(ans1<0)ans1+=mod;
	printf("%d\n%d\n%d\n", ans1, ans2, (m-1-ans1-ans2+(mod<<1))%mod);
	return 0;
}
