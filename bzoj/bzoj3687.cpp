/*
f[i]表示和为i的集合个数为奇数还是偶数, 
f<<x表示f集合加上x后的集合,每次加入一个数,就用原集合异或一下这个集合就可以了. 
*/
#include<bits/stdc++.h>
#include<bitset>
using namespace std;
int n,x,sum,ans;
bitset<2000000> a;
int main() {
	scanf("%d",&n);
	a[0]=1;
	while(n--) {
		scanf("%d",&x);
		sum+=x;
		a^=(a<<x);
	}
	for(int i=1; i<=sum; i++)
		if(a[i])ans^=i;
	printf("%d",ans);
	return 0;
}
