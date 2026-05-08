#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll fib[50]={0,1,1,2,3,5,8,13,21,34,55,89,144,233,377,610,987,1597,2584,
			4181,6765,10946,17711,28657,46368,75025,121393,196418,317811,
			514229,832040,1346269,2178309,3524578,5702887,9227465,14930352,
			24157817,39088169,63245986,102334155,165580141,267914296,
			433494437,701408733,0,0,0,0,0};
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read();T--;){
		long long n=read();bool flag=0;
		for(int i=0;i<=44;i++)
			for(int j=i;j<=44;j++)
				if(fib[i]*fib[j]==n)
					{flag=1;goto TAK;}
		puts("NIE");
		TAK:if(flag==1)puts("TAK");
	}
	return 0;
}
