/*
先把序列从小到大排序.
假设当前神秘数为ans,则[1,ans-1]一定能用S集合中的数表示。然后如果当前加入一个数字a,则可以分为两类讨论.
1，若a<=ans,则当前可以将区间变长为：[1,ans+a-1]  ，然后神秘数变为ans+a.
2，若a>ans,则区间中有空，ans不变.
然后ans从1开始，每次求小于ans的数的和get,ans变为get+1.
这里用可持久化线段树维护即可.
*/
#include<bits/stdc++.h>
#define _ 100005
#define __ 4000005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[_],mx,tot,root[_];
struct JZM_tree{
	int ch[2],sum;
}t[__];
void add(int pre,int &now,int l,int r,int val){//值域线段树. 
	if(!now)now=++tot;
	t[now].sum=t[pre].sum+val;
	if(l==r)return;
	int mid=(l+r)>>1;
	if(mid>=val)t[now].ch[1]=t[pre].ch[1],add(t[pre].ch[0],t[now].ch[0],l,mid,val);
	else t[now].ch[0]=t[pre].ch[0],add(t[pre].ch[1],t[now].ch[1],mid+1,r,val);
}
int query(int pre,int now,int l,int r,int val){
	if(val>=r)return t[now].sum-t[pre].sum;
	int mid=(l+r)>>1;
	if(mid<val)return query(t[pre].ch[0],t[now].ch[0],l,mid,val)
					+query(t[pre].ch[1],t[now].ch[1],mid+1,r,val);
	else return query(t[pre].ch[0],t[now].ch[0],l,mid,val);
}
int main(){
	n=read();int l,r,ans,get;
	for(int i=1;i<=n;i++)a[i]=read(),mx=max(mx,a[i]); 
	for(int i=1;i<=n;i++)add(root[i-1],root[i],1,mx,a[i]);
	for(int m=read();m;m--){
		l=read(),r=read(),ans=1;
		for(;;ans=get+1){
			get=query(root[l-1],root[r],1,mx,ans);
			if(get<ans)break;
		}
		printf("%d\n", ans);
	}
	return 0;
}
