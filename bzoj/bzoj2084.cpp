#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read() {
	ll x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int N,n,f[2000005];ll ans;
char ss[1000005],s[2000005];
bool check(int i,int len){
	return s[i+len]-'0'+s[i-len]-'0'==1||(s[i+len]=='#'&&s[i-len]=='#');
}
int main() {
	N=read(),n=N<<1|1;
	scanf("%s", ss+1);
	for(int i=1;i<=N;i++)	
		s[i<<1]=ss[i],s[i<<1|1]='#';
	s[0]='@',s[1]='#',s[n+1]='&';
	int mx=0,id=0;
	for(int i=1;i<=n;i+=2){
		f[i]=mx>i?min(f[id*2-i],mx-i):1;
		for(;check(i,f[i]);f[i]++);
		if(i+f[i]>mx)mx=i+f[i],id=i;
	}
	for(int i=1;i<=n;i+=2)
		ans+=(f[i]-1)/2;
	printf("%lld\n", ans);
	return 0;
}
