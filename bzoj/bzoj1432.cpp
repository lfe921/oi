#include<bits/stdc++.h>
using namespace std;
int main(){
	int n,k;
	scanf("%d%d", &n, &k);
	if(n==1)return printf("1\n"),0;
	printf("%d\n", min(k*2,(n-k+1)*2));
	return 0;
}
