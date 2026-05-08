#include<bits/stdc++.h>
#define ll long long
#define num ch-'0'
using namespace std;
int a[3000005],n,p;
void read(int &x) {
	int f=1;
	x=0;
	char s=getchar();
	while(s<'0'||s>'9') {
		if(s=='-')f=-1;
		s=getchar();
	}
	while(s>='0'&&s<='9') {
		x=x*10+s-'0';
		s=getchar();
	}
	x*=f;
}
void print(int x) {
	if(x<0) {
		putchar('-');
		x=-x;
	}
	if(x>9)
		print(x/10);
	putchar(x%10+'0');
}
int main() {
	read(n);
	read(p);
	a[1]=1;
	printf("1\n");
	for(int i=2; i<=n; i++) {
		a[i]=(ll)(p-p/i)*a[p%i]%p;
		print(a[i]);printf("\n");
	}
	return 0;
}
