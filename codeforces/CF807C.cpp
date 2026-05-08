//https://blog.csdn.net/littlewhite520/article/details/71437684
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int x,y,p,q,Gcd;
int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
int main(){
	for(int T=read();T--;){
		x=read(),y=read(),p=read(),q=read();
		if(p==q)puts(x==y?"0":"-1");else
		if(p==0)puts(x==0?"0":"-1");else
		{
			Gcd=gcd(p,q),p/=Gcd,q/=Gcd;
			printf("%lld\n", (long long)max((x-1)/p+1,(y-x-1)/(q-p)+1)*q-y);
		}
	}
	return 0;
}
