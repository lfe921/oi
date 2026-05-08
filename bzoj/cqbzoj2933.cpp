/*f[i]=f[j]+|j-(a[i]+i+1)|		(i<j<=n+1)
--->
f[i]=f[j]+j-(a[i]+i+1)	j>=a[i]+i+1
f[i]=f[j]-j+a[i]+i+1	j<a[i]+i+1
*/
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[100005];
struct seg_tree{
	int l,r,mn1,mn2;
	//mn1: [i+1,a[i]+i]之间f[j]-j的最小值. 
	//mn2: [a[i]+i+1,n+1]之间f[j]+j的最小值. 
}s[400005];
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r;
	s[id].mn1=s[id].mn2=1000000000;
	if(l==r)return;int mid=(l+r)>>1;
	build(id<<1,l,mid);build(id<<1|1,mid+1,r);
}
void modify(int id,int po,int v){
	if(s[id].l==s[id].r){
		s[id].mn1=min(s[id].mn1,v-po);
		s[id].mn2=min(s[id].mn2,v+po);
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	int lid=id<<1,rid=lid|1;
	if(mid>=po)modify(lid,po,v);
	else modify(rid,po,v);
	s[id].mn1=min(s[lid].mn1,s[rid].mn1);
	s[id].mn2=min(s[lid].mn2,s[rid].mn2);
}
int query(int id,int l,int r,int OwO){
	if(s[id].l==l&&s[id].r==r){
		if(OwO)return s[id].mn2;return s[id].mn1;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return query(id<<1,l,r,OwO);
	else if(mid<l)return query(id<<1|1,l,r,OwO);
	else return min(query(id<<1,l,mid,OwO),query(id<<1|1,mid+1,r,OwO));
}
int ask(int id,int l,int r,int OwO){
	if(r<l)return 1000000000;
	return query(id,l,r,OwO);
}
int main(){
	freopen("test.in","r",stdin);
	n=read();int dp;
	for(int i=1;i<=n;i++)a[i]=read();
	build(1,1,n+1);modify(1,n+1,0);
	for(int i=n;i>=1;i--){
		dp=min(ask(1,i+1,min(a[i]+i,n+1),0)+a[i]+i+1,ask(1,a[i]+i+1,n+1,1)-a[i]-i-1);
		modify(1,i,dp);
	}
	printf("%d\n", dp);
	return 0;
}
