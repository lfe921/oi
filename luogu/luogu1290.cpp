#include<cstdio>
using namespace std;
void swap(int &p,int &q){
	int yjq=p;p=q;q=yjq;
}
int main() {
	int x;
	scanf("%d",&x);
	while (x--) {
		bool f=true;
		int n,m;
		scanf("%d%d",&n,&m);
		for(;;) {
			if (n<m)swap(n,m);
			if (n%m==0 || n-m>m)break;
			n-=m;
			f=!f;
		}
		if (f)printf("Stan wins\n");
		else printf("Ollie wins\n");
	}
	return 0;
}
