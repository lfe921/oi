#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[500005],mx[500005][20],two[32],lg[500005];
int po[500005][32],mn[500005][32],top[32];
long long ans;
int Max(int l,int r){
	int Log=lg[r-l+1],R=mx[r-two[Log]+1][Log];
	return a[mx[l][Log]]>a[R]?mx[l][Log]:R;
}
void solve(int l,int r){
	if(l>r)return;int mid=Max(l,r),L=l-1,R=r+1;
	for(int i=0;i<=30;i++)if((a[mid]&two[i])==0){
		if(mn[mid][i]>0)L=max(L,po[mn[mid][i]][i]);
		if(mn[mid][i]<top[i])R=min(R,po[mn[mid][i]+1][i]);
	}
	ans-=(long long)(mid-L)*(R-mid);
//	cout<<L<<" "<<mid<<" "<<R<<endl;
	solve(l,mid-1),solve(mid+1,r);
}
int main(){
	n=read(),two[0]=1,ans=(long long)n*(n+1)/2;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)mx[i][0]=i,lg[i]=log2(i);
	for(int i=1;i<=30;i++)two[i]=two[i-1]<<1;
	for(int j=1;j<=17;j++)for(int i=1;i<=n;i++)
		mx[i][j]=a[mx[i][j-1]]>a[mx[i+two[j-1]][j-1]]?mx[i][j-1]:mx[i+two[j-1]][j-1];
	for(int j=0;j<=30;j++)for(int i=1;i<=n;mn[i][j]=top[j],i++)
		if(a[i]&two[j])po[++top[j]][j]=i;
//	for(int j=0;j<=30;j++){
//		cout<<top[j]<<": ";
//		for(int i=1;i<=top[j];i++)cout<<po[i][j]<<" ";
//		cout<<endl;
//	}
	solve(1,n);
	printf("%lld\n", ans);
	return 0;
}
