#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
int n,a[2005],b[2005];
int main() {
	scanf("%d", &n);
	rep(i,1,n)scanf("%d", &a[i]);
	rep(i,1,n)scanf("%d", &b[i]);
	sort(a+1,a+1+n);	sort(b+1,b+1+n);
	int t1=1,t2=1,t3=n,t4=n,cnt=0;
	for(int i=1; i<=n; i++) {
		if(a[t3]>b[t4])t3--,t4--,cnt++;
		else if(a[t1]>b[t2])t1++,t2++,cnt++;
		else if(a[t1]<b[t4])t1++,t4--,cnt--;
	}
	printf("%d\n", 200*cnt);
	return 0;
}
//动规，f[i,j]表示田忌第i匹马到第j匹马最大的胜利次数
//cost(a[i],b[k])表示田忌第i匹马和齐王第k匹马比赛的结果
//f[i,j]=max(f[i+1,j]+cost(a[i],b[k]), f[i,j-1]+cost(a[j],b[k]))
/*动归解法
#include<bits/stdc++.h>
using namespace std;
int n;
int a[2005],b[2005],f[2005][2005];
bool cmp(int a,int b) {return a>b;}
int cost(int x,int y) {
	if(x>y)return 1;
	if(x<y)return -1;
	return 0;
}
int main() {
	cin>>n;
	for(int i=1; i<=n; i++)cin>>a[i];
	for(int i=1; i<=n; i++)cin>>b[i];
	sort(a+1,a+n+1,cmp);sort(b+1,b+n+1,cmp);
	for(int i=1; i<=n; i++) f[i][i]=cost(a[i],b[n]);
	for(int k=n-1; k>=1; k--)
		for(int i=1; i<=k; i++) {
			int j=i+n-k;
			f[i][j]=max(f[i+1][j]+cost(a[i],b[k]),f[i][j-1]+cost(a[j],b[k]));
		}
	cout<<f[1][n]*200<<endl;
	return 0;
}
*/
