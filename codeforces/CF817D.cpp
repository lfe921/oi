#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[1000005],l[1000005],r[1000005];
long long ans;
bool cmp1(int id1,int id2,bool f){
	return f?a[id1]>=a[id2]:a[id1]<=a[id2];
}
bool cmp2(int id1,int id2,bool f){
	return f?a[id1]>a[id2]:a[id1]<a[id2];
}
void solve(bool f){
	for(int i=1;i<=n;i++)l[i]=r[i]=i;
	for(int i=2,now;i<=n;l[i++]=now)
		for(now=i;now>1&&cmp1(i,now-1,f);now=l[now-1]);
	for(int i=n-1,now;i>=1;r[i--]=now)
		for(now=i;now<n&&cmp2(i,now+1,f);now=r[now+1]);
	if(f)for(int i=1;i<=n;i++)ans+=1LL*a[i]*(i-l[i]+1)*(r[i]-i+1);
	else for(int i=1;i<=n;i++)ans-=1LL*a[i]*(i-l[i]+1)*(r[i]-i+1);
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	solve(0),solve(1);
	printf("%lld\n", ans);
	return 0;
}
