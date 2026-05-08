#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int a[10005],vis[1000005],ans[1000005],maxa;
int ret(int mx){
	if(ans[mx])return ans[mx];
	int tot=0,now=mx;
	while(now<=maxa)tot+=vis[now],now+=mx;
	return ans[mx]=tot;
}
int main(){
	int n=read();
	rep(i,1,n)a[i]=read(),vis[a[i]]++,maxa=max(maxa,a[i]);
	int mx=maxa;
	rep(i,1,n){
		while(mx>=2&&ret(mx)<i)mx--;
		printf("%d\n", mx);
	}
	return 0;
}
