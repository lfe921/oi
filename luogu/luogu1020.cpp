#include<cstdio>
#include<string.h>
#include<iostream>
#define maxn 100005
using namespace std;
int a[maxn];
int dp[maxn];
int n,l,r,mid,ans1,ans2;
int main() {
	while(scanf("%d",&a[++n])!=EOF)continue;//如果能输入就继续输入 
	n--;
	dp[0]=123419341;//这个数要大于50000，不然可能就无法更新
	for(int i=1; i<=n; i++) {
		if(dp[ans1]>=a[i]) {
			dp[ans1+1]=a[i];//结束点为a[i]
			ans1++; //当前最长不上升序列的长度加一
		} else { //二分查找
			l=0;
			r=ans1;
			while(l<r) {
				mid=(l+r)/2;
				if(dp[mid]>=a[i])l=mid+1;
				else {
					r=mid;
				}
			}
			if(l!=0)dp[l]=a[i];
		}
	}
	cout<<ans1<<endl;//第一问的答案
	memset(dp,-1,sizeof(dp));//前面要尽量小，不然无法更新
	for(int i=1; i<=n; i++) {
		if(dp[ans2]<a[i]) {
			dp[ans2+1]=a[i];//结束点为a[i]
			ans2++; //当前最长上升序列长度加一
		} else { //二分查找
			l=0;
			r=ans2;
			while(l<r) {
				mid=(l+r)/2;
				if(dp[mid]>=a[i])r=mid;
				else {
					l=mid+1;
				}
			}
			dp[l]=a[i];
		}
	}
	cout<<ans2<<endl;//第二个答案
}
