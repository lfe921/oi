#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define inf 2000000000
using namespace std;
fastread
int n,a[100005],b[100005],ans1,ans2;
set<int> q;
int solve(int a[],int b[]) {
	int l1=1,r1=n,l2=1,r2=n,ans=0;
	while(l1<=r1&&l2<=r2) {
		if(a[l1]>b[l2]) {
			ans+=2;
			l1++,l2++;
		} else if(a[r1]>b[r2]) {
			ans+=2;
			r1--,r2--;
		} else {
			if(a[l1]==b[r2])ans++;
			l1++,r2--;
		}
	}
	return ans;
}
int main() {
	n=read();
	rep(i,1,n)rd(a[i]);rep(i,1,n)rd(b[i]);
	sort(a+1,a+n+1);sort(b+1,b+n+1);
	printf("%d %d\n", solve(a,b), 2*n-solve(b,a));
	return 0;
}
