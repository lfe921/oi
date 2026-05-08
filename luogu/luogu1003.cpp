#include<bits/stdc++.h>
using namespace std;
int n,x[10010],y[10010],l1[10010],l2[10010],askx,asky,ans=-1;
int main() {
	scanf("%d", &n);
	for(int i=1; i<=n; i++)
		scanf("%d%d%d%d", &x[i], &y[i], &l1[i], &l2[i]);
	scanf("%d%d", &askx, &asky);
	for(int i=n; i>=1; i--) {
		if(x[i]<=askx&&y[i]<=asky&&x[i]+l1[i]>=askx&&y[i]+l2[i]>=asky) {
			ans=i;break;
		}
	}
	printf("%d\n", ans);
	return 0;
}
