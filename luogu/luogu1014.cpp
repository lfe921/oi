#include<bits/stdc++.h>
using namespace std;
int main(){
	int n,m=1;scanf("%d", &n);
	while(n>m){n-=m;m++;}
	if(m&1)printf("%d/%d\n", m-n+1, n);
	else printf("%d/%d\n", n, m-n+1);
	return 0;
}
