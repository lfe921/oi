#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,f[2005][2005],ans;
struct node{
	int x,y;
	inline bool operator < (const node &B) const {return x>B.x;}
}a[2005];
//f[i][j]表示前i件物品中，满足还剩j个挂钩空着的最大愉悦值. 
//有些时候,j-a[i]+1为负数也可能有意义,因为挂钩的位置没有要求,只要后来的挂钩能把j补成非负数就是合法的. 
//把挂饰按能提供的挂钩数量从大到小排序，就能避免这种情况. 
int main() {
//	freopen("data.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++)a[i].x=read(),a[i].y=read();
	sort(a+1,a+1+n);memset(f,-0x3f,sizeof(f)),f[0][1]=0;
	for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)
		f[i][j]=max(f[i-1][j],f[i-1][max(j-a[i].x+1,1)]+a[i].y);
	for(int i=0;i<=n;i++)ans=max(ans,f[n][i]);
	printf("%d\n", ans);
	return 0;
}
