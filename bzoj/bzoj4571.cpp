#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[200005],root[200005],siz;
struct JZM_tree{
	int ls,rs,sum;
}t[4000005];
void insert(int &now,int lst,int l,int r,int val){
//	cout<<now<<" "<<lst<<" "<<l<<" "<<r<<" "<<val<<endl;
	now=++siz;t[now]=t[lst],t[now].sum++;
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=val)insert(t[now].ls,t[lst].ls,l,mid,val);
	else insert(t[now].rs,t[lst].rs,mid+1,r,val);
}
bool query(int rt1,int rt2,int l,int r,int ql,int qr){
//	cout<<l<<" "<<r<<" "<<ql<<" "<<qr<<endl;
	if(l==ql&&r==qr)return t[rt2].sum>t[rt1].sum;
	int mid=(l+r)>>1;
	if(mid>=qr)return query(t[rt1].ls,t[rt2].ls,l,mid,ql,qr);else
	if(mid<ql)return query(t[rt1].rs,t[rt2].rs,mid+1,r,ql,qr);else
	return query(t[rt1].ls,t[rt2].ls,l,mid,ql,mid)|query(t[rt1].rs,t[rt2].rs,mid+1,r,mid+1,qr);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();int mx=(1<<18);
	for(int i=1;i<=n;i++)
		a[i]=read(),insert(root[i],root[i-1],0,mx,a[i]);//,mx=max(mx,a[i]);
	for(int x,b,l,r,ans=0,ll,rr;m--;ans=0){
		b=read(),x=read(),l=read(),r=read();
		for(int i=17;i>=0;i--){
			if((b&(1<<i))==0)ans^=(1<<i);
			ll=max(ans-x,0),rr=(ans|((1<<i)-1))-x;
			if(rr<0||!query(root[l-1],root[r],0,mx,ll,rr))ans^=(1<<i);
		}
		printf("%d\n", (ans^b));
	}
	return 0;
}
