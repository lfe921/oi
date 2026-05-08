#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
int a[205],b[205],n,bj;
int main() {
	a[0]=b[0]=1;
	scanf("%d", &n);
	for(int i=2; i<=n; i++) {
		for(int j=0; j<=100; j++)
			b[j]*=i;
		for(int j=0; j<=100; j++) {
			if(b[j]>=10) {
				b[j+1]+=b[j]/10;
				b[j]%=10;
			}
		}
		for(int z=0; z<=100; z++) {
			a[z]+=b[z];
			if(a[z]>=10) {
				a[z+1]+=a[z]/10;
				a[z]%=10;
			}
		}
	}
	for(int i=100-1; i>=0; i--)
		if(a[i]!=0) {
			bj=i;
			break;
		}
	for(int j=bj; j>=0; j--)
		printf("%d", a[j]);
	return 0;
}
