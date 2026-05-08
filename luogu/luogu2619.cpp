#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
int n,c,ans,vv,kk;
struct money {
	int v,k;
} a[21];
bool cmp(const money& A,const money& B) {
	return A.v>B.v;
}
int main() {
	scanf("%d%d", &n, &c);
	int num=0;
	for(int i=1; i<=n; i++) {
		scanf("%d%d", &vv, &kk);
		if(vv>=c) {
			ans+=kk;
		} else {
			a[++num].v=vv;
			a[num].k=kk;
		}
	}
	sort(a+1,a+1+num,cmp);
	while(1) {
		int ans1=c;
		for(int i=1; i<=num; i++) {
			if(a[i].k>0&&ans1>=a[i].v) {
				for(; a[i].k>0&&ans1>=a[i].v;) {
					ans1-=a[i].v;
					a[i].k--;
				}
			}
		}
		if(ans1>0)
			for(int j=num; j>0; j--)
				if(a[j].v>=ans1&&a[j].k>0) {
					ans1-=a[j].v;
					a[j].k--;
					break;
				}
		if(ans1>0)break;
		ans++;
	}
	printf("%d", ans);
	return 0;
}
