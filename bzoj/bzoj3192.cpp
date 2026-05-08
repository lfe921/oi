#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,N,po;
struct node{
	int x,id;
}a[100005];
bool cmp(node A,node B){return A.x>B.x;}
int c[100005];
void modify(int x,int v){
	for(;x<=N;x+=(x&(-x)))c[x]+=v;
}
int query(int x){
	int ret=0;for(;x;x-=(x&-x))ret+=c[x];return ret;
}
long long ans;
int main(){
	po=n=read(),m=read(),N=n+m;
	for(int i=n;i>=1;i--)a[i].x=read(),a[i].id=i;
	for(int i=n+1;i<=N;i++)a[i].x=read(),a[i].id=i;
	sort(a+1,a+1+N,cmp);
	for(int i=1;i<=N;i++)modify(i,1);
	for(int i=1;i<=N;i++){
		if(a[i].id>po)ans+=query(a[i].id-1)-query(po);
		else ans+=query(po)-query(a[i].id);
		modify(a[i].id,-1),po=a[i].id;
	}
	printf("%lld\n", ans);
	return 0;
}
