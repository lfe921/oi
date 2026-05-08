#include<bits/stdc++.h>
#define _ 1000005
#define lbt(x) (x&(-x))
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,C,m,a[_],lst[_],nxt[_],ans[_];
struct query{int l,r,id;}q[_];
bool cmp(query A,query B){return A.l<B.l;}
//--------BIT--------//
int c[_];
void add(int x,int val){
	for(int i=x;i<=n;i+=lbt(i))c[i]+=val;
}
int query(int x){
	int ret=0;
	for(int i=x;i;i-=lbt(i))ret+=c[i];
	return ret;
}
//--------BIT--------//
int main(){
	n=read(),C=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=n;i>=1;i--)
		nxt[a[i]]=lst[a[i]],lst[a[i]]=i;
	for(int i=1;i<=C;i++)
		if(nxt[lst[i]])add(nxt[lst[i]],1);
	for(int i=1;i<=m;i++)
		q[i].l=read(),q[i].r=read(),q[i].id=i;
	sort(q+1,q+1+m,cmp);
	int p=1;
	for(int i=1;i<=m;i++){
		for(;p<q[i].l;p++){
			if(nxt[p])add(nxt[p],-1);
			if(nxt[nxt[p]])add(nxt[nxt[p]],1);
		}
		ans[q[i].id]=query(q[i].r)-query(q[i].l-1);
	}
	for(int i=1;i<=m;i++)printf("%d\n", ans[i]);
	return 0;
}
