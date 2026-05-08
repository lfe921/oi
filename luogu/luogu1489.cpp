#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[201],dp[201],x,y,tot;
int main(){
	scanf("%d", &n);
	for(int i=1;i<=n;i++){
		scanf("%d", &a[i]);
		tot+=a[i];
	}
	for(int i=1;i<=(n>>1);i++){
		x+=a[i];
	}
	y=tot-x;
	int tmp=abs(x-y);
	for(int i=1;i<=(n>>1);i++){
		for(int j=(n>>1)+1;j<=n;j++){
			if(abs(x-2*a[i]-y+2*a[j])<tmp){
				tmp=abs(x-y-2*a[i]+2*a[j]);
				x=x-a[i]+a[j];y=y-a[j]+a[i];
				swap(a[i],a[j]);
			}
		}
	}
	printf("%d %d\n", min(x,y),max(x,y));
	return 0;
}
