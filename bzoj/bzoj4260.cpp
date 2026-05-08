#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[400005],mx1[400005],mx2[400005];
int ch[15000005][2],sz=1,ans;
void ins(int x){
	int now=1;bool op;
	for(int i=31;i>=0;i--){
		op=(x&(1<<(i-1)))?1:0;
		if(!ch[now][op])ch[now][op]=++sz;
		now=ch[now][op];
	}
}
int query(int x){
	int ret=0,now=1;bool op;
	for(int i=31;i>=0;i--){
		op=(x&(1<<(i-1)))?1:0;
		if(ch[now][!op])ret+=(1<<(i-1)),now=ch[now][!op];
		else now=ch[now][op];
	}
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),ins(0);
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,sum=0;i<=n;i++){
		sum^=a[i],ins(sum);
		mx1[i]=max(mx1[i-1],query(sum));
	}
	for(int i=n,sum=0;i>=1;i--){
		sum^=a[i],ins(sum);
		mx2[i]=max(mx2[i+1],query(sum));
	}
	for(int i=1;i<n;i++)ans=max(ans,mx1[i]+mx2[i+1]);
	printf("%d\n", ans);
	return 0;
}
