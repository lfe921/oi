#include<bits/stdc++.h>
using namespace std;
int a[10];
char c1,c2;
int main() {
	for(int i=1; i<=3; i++) {
		scanf("%c:=%c;",&c1,&c2);
		a[i]=c2-'0';
	}
	printf("%d %d %d\n",a[1],a[2],a[3]);
	return 0;
}
