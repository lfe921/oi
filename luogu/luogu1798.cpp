#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
int a[500010];
int n,k,m,tot,x,y;
int main(){
	scanf("%d%d%d", &n, &k, &m);
	memset(a,0,sizeof(a));
	for(int i=1;i<=k;i++) {
		scanf("%d%d",&x,&y);
		if(y==0) a[++tot]=n-x;
		else a[++tot]=x-n;
	}
	sort(a+1,a+k+1);
	a[0]=a[k];//刚好整数趟搬完
	printf("%lld",(long long)(ceil(m/k)*2*(n-1)+a[m%k]));//ceil:向上取整 
	return 0;
}
