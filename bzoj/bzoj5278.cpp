#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())(fu|=(ch=='-'));
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,ans;
struct node {
	int x,id,xx;
} a[100005];
bool cmp(node A,node B) {return A.x==B.x?A.id<B.id:A.x<B.x;}
bool back(node A,node B) {return A.id<B.id;}
int c[100005];
void mdf(int x,int v){
	for(int i=x;i<=n;i+=(i&(-i)))c[i]+=v;
}
int ask(int x){
	int ret=0;for(;x;x-=(x&-x))ret+=c[x];return ret;
}
int main() {
	n=read();
	for(int i=1; i<=n; i++)
		a[i].x=read(),a[i].id=i,a[i].xx=0;
	sort(a+1,a+1+n,cmp);
	for(int i=1;i<=n;i++)a[i].xx=i;
	sort(a+1,a+1+n,back);
	for(int i=1;i<=n;i++){
		mdf(a[i].xx,1);
		ans=max(ans,i-ask(i));
	}
	printf("%d\n", max(ans,1));
	return 0;
}
