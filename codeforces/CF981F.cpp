//http://codeforces.com/blog/entry/59713
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,L,mid,topa,topb,ans;
int a[400005],b[400005],rd[200005];
bool check(){
	topb=0;int i,j;
	for(i=1;i<=n;i++)if(rd[i]>=mid)	b[++topb]=rd[i];
	for(i=1;i<=n;i++)if(rd[i]<L-mid)b[++topb]=rd[i]+L;
	for(i=1,j=1;i<=topb;i++,j++){
		for(;j<=topa&&abs(a[j]-b[i])>mid;j++);
		if(j>topa)break;
	}
	return i>topb;
}
int main(){
	n=read(),topa=n<<1,L=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)rd[i]=read();
	sort(a+1,a+1+n);sort(rd+1,rd+1+n);
	for(int i=1;i<=n;i++)a[i+n]=a[i]+L;
	for(int l=0,r=(L<<1);l<=r;){
		mid=(l+r)>>1;
		check()?ans=mid,r=mid-1:l=mid+1;
	}
	printf("%d\n", ans);
	return 0;
}
