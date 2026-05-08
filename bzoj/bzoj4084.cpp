//https://blog.csdn.net/sinat_27410769/article/details/46754209
#include<bits/stdc++.h>
#include<map>
#define ll long long
#define ull unsigned long long
#define base 2333
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
map<ll,int> mp;
int n,m,len1,len2,mid;
string s[4000005],t[4000005];
ull p[4000005],f[4000005];
ll ans;
ull Hash(int l,int r){
	if(l>r)return 0;
	return f[r]-f[l-1]*p[r-l+1];
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),len1=read(),len2=read();
	if(len1<len2){
		for(int i=1;i<=n;i++)cin>>t[i];
		for(int i=1;i<=m;i++)cin>>s[i];
		n^=m^=n^=m,len1^=len2^=len1^=len2;
	}
	else {
		for(int i=1;i<=n;i++)cin>>s[i];
		for(int i=1;i<=m;i++)cin>>t[i];
	}
	p[0]=1,mid=(len1+len2)>>1;
	for(int i=1;i<=n+m;i++)p[i]=p[i-1]*base;
	for(int i=1;i<=m;i++){
		ull HASH=0;
		for(int j=0;j<len2;j++)HASH=HASH*base+t[i][j]-'a'+1;
		mp[HASH]++;
	}
	for(int i=1;i<=n;i++){
		for(int j=0;j<len1+len2;j++)f[j+1]=f[j]*base+s[i][j%mid]-'a'+1;
		ull HASH=0;
		for(int j=mid;j<len1;j++)HASH=HASH*base+s[i][j]-'a'+1;
		for(int j=1;j<=mid;j++)if(Hash(j,j+len1-mid-1)==HASH)
			ans+=mp[Hash(j+len1-mid,j+mid-1)];
	}
	printf("%lld\n", ans);
	return 0;
}
