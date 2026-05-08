#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
using namespace std;
fastread
int n,top,a[80001],s[80001];
long long ans;
int main() {
	rd(n);
	rep(i,1,n)rd(a[i]);
	rep(i,1,n){
		if(a[i]<s[top])ans+=top;
		else {
			while(top&&a[i]>=s[top])top--;
			ans+=top;
		}
		s[++top]=a[i];
	}
	printf("%lld\n", ans);
	return 0;
}
