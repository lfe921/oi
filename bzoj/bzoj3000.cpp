#include<bits/stdc++.h>
using namespace std;
int n,k;double ans,e=exp(1);
int main() {
	while(~scanf("%d%d", &n, &k)){
		if(n<=1000){ans=0;for(int i=1;i<=n;i++)ans+=log(i);printf("%lld\n", (long long)(ans/log(k)+1));}
		else printf("%lld\n", (long long)((log(2.00*3.1415926535897932384626*n)/2+log(n/e)*n)/log(k)+1));
	}
	return 0;
}
