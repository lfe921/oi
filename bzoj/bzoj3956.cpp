#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,type,a[300005],ans;
int q[300005],top,tot;
struct qj{//Çø¼ä. 
	int l,r;
}c[600005];
inline bool cmp(const qj &A,const qj &B){
	return A.l==B.l?A.r<B.r:A.l<B.l;
}
int root[300005],sz;
struct JZM_tree{
	int ls,rs,siz;
}t[12000005];
void insert(int &id,int pre,int l,int r,int po){
	id=++sz,t[id]=t[pre];t[id].siz++;
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=po)insert(t[id].ls,t[pre].ls,l,mid,po);
	else insert(t[id].rs,t[pre].rs,mid+1,r,po);
}
int query(int id1,int id2,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return t[id2].siz-t[id1].siz;int mid=(l+r)>>1;
	if(mid>=qr)return query(t[id1].ls,t[id2].ls,l,mid,ql,qr);else
	if(mid<ql)return query(t[id1].rs,t[id2].rs,mid+1,r,ql,qr);else
	return query(t[id1].ls,t[id2].ls,l,mid,ql,mid)+query(t[id1].rs,t[id2].rs,mid+1,r,mid+1,qr);
}
int main() {
	n=read(),m=read(),type=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++){
		for(;top&&a[q[top]]<a[i];top--);
		if(top&&a[q[top]]>a[i])
			c[++tot]=(qj){q[top],i};
		q[++top]=i;
	}
	top=0;
	for(int i=n;i>=1;i--){
		for(;top&&a[q[top]]<a[i];top--);
		if(top&&a[q[top]]>=a[i])
			c[++tot]=(qj){i,q[top]};
		q[++top]=i;
	}
	sort(c+1,c+1+tot,cmp);
//	cout<<"tot: "<<tot<<endl;
//	for(int i=1;i<=tot;i++)cout<<c[i].l<<" ";cout<<endl;
//	for(int i=1;i<=tot;i++)cout<<c[i].r<<" ";cout<<endl;
	int now=1;
	for(int i=1;i<=n;i++){
		root[i]=root[i-1];
		for(;now<=tot&&c[now].l==i;now++)
			insert(root[i],root[i],1,n,c[now].r);
	}
	for(int x,y;m--;){
		x=read(),y=read();
		if(type){
			x=(x+ans-1)%n+1,y=(y+ans-1)%n+1;
			if(x>y)x^=y^=x^=y;
		}
		printf("%d\n", (ans=query(root[x-1],root[y],1,n,x,y)));
	}
	return 0;
}
