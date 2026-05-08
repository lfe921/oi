#include<iostream>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<algorithm>
using namespace std;
/*树状数组*/
int n,a,b,c[500005];
int lowbit(int x) {
	return x&-x;
}
void add(int x,int val) {
	while(x<=n) {
		c[x]+=val;
		x+=lowbit(x);
	}
}
int sum(int x) {
	int summ=0;
	while(x) {
		summ+=c[x];
		x-=lowbit(x);
	}
	return summ;
}
int main() {
	int m;
	scanf("%d%d", &n, &m);
	for(int i=1; i<=n; i++) {
		scanf("%d", &a);
		add(i,a-b);//差分，一定要记住！！！！！！！ 
		b=a;
	}
	for(int i=1; i<=m; i++) {
		int mastervegetable;
		scanf("%d", &mastervegetable);
		if(mastervegetable==1) {
			int x,y,z;
			scanf("%d%d%d", &x, &y, &z);
			add(x,z);	 //巧妙方法，见lxsPPT 
			add(y+1,-z); //巧妙方法，见lxsPPT 
		} else {
			int x;
			scanf("%d", &x);
			printf("%d\n", sum(x));
		}
	}
	return 0;
}
