#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a,q[250005],top,ans;
int main(){
//	freopen("test.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++){
		read(),a=read();
		for(;a<=q[top];top--)if(a==q[top])ans++;
		q[++top]=a;
	}
	printf("%d\n", n-ans);
	return 0;
}
