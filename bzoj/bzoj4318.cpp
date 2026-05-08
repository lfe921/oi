//假如这个01串使确定的，考虑每新增一个位置.
//如果这个位置是0 ，则贡献为0 ，否则贡献为(x+1)^3-x^3=3*x^2+3*x+1 ，其中x 为加入之前最长的全1后缀的长度.  
#include<bits/stdc++.h>
#define db double
using namespace std;
int n,now;db tmp,yicifang[2],ercifang[2],dp[2];
int main(){
	scanf("%d", &n);
	for(int i=1;i<=n;i++){
		scanf("%lf", &tmp);
		now^=1;
		yicifang[now]=(yicifang[now^1]+1)*tmp;
		ercifang[now]=(ercifang[now^1]+2*yicifang[now^1]+1)*tmp;
		dp[now]=dp[now^1]+(3*yicifang[now^1]+3*ercifang[now^1]+1)*tmp; 
	}
	printf("%.1lf\n", dp[now]);
	return 0;
}
