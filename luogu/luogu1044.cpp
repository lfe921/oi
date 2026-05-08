#include<bits/stdc++.h>
using namespace std;
long long n,f[756];//最多到755，否则爆long long 
main() {
	scanf("%lld", &n);f[0]=1;
	for(int i=1; i<=n; i++)
		f[i]=f[i-1]*(4*i-2)/(i+1);//卡特兰数递推公式 
	printf("%lld\n", f[n]);
}
