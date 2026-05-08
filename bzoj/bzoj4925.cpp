#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,p,a[10005];
struct line{
	int l,r;
}b[1005],c[1005],tmp;
bool cmp(line A,line B){
	return A.l==B.l?A.r<B.r:A.l<B.l;
}
int d[2000005],po,mx,now;
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=m;i++)
		b[i].l=read(),b[i].r=read();
	sort(b+1,b+1+m,cmp);
	tmp=b[1];
	for(int i=2;i<=m;i++){
		if(b[i].l<=tmp.r)tmp.r=max(tmp.r,b[i].r);
		else c[++p]=tmp,tmp=b[i];
	}
	c[++p]=tmp;m=p;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			d[c[j].l-a[i]+1000001]++;
			d[c[j].r-a[i]+1000002]--;
		}
	}
	po=1000001;
	for(int i=1;i<=2000004;i++){
		now+=d[i];
		if(now>mx)mx=now,po=abs(i-1000001);
		else if(now==mx)po=min(po,abs(i-1000001));
	}
	printf("%d %d\n", po, mx);
	return 0;
}
