#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[50005];
struct query{
	int type,l,r,k;
}q[50005];
int lsh[100005],lxs;
struct JZM_tree{
	int ls,rs,siz;
}t[5000005];
int root[50005],sz;
void build(int &id,int pre,int l,int r,int po,int v){
	id=++sz,t[id]=t[pre];t[id].siz+=v;
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=po)build(t[id].ls,t[pre].ls,l,mid,po,v);
	else build(t[id].rs,t[pre].rs,mid+1,r,po,v);
}
void insert(int &id,int pre,int l,int r,int po,int v){
	if(!id)id=++sz,t[id]=t[pre];t[id].siz+=v;
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=po)insert(t[id].ls,t[pre].ls,l,mid,po,v);
	else insert(t[id].rs,t[pre].rs,mid+1,r,po,v);
}
int c_rt[50005],c_rt1[30],c_rt2[30],c_tp1,c_tp2;
int q_rank(int id1,int id2,int l,int r,int po){
	if(po>r){
		int ret=t[id2].siz-t[id1].siz;
		for(int i=1;i<=c_tp1;i++)ret-=t[c_rt1[i]].siz;
		for(int i=1;i<=c_tp2;i++)ret+=t[c_rt2[i]].siz;
		return ret;
	}
	int mid=(l+r)>>1,rt1[30],rt2[30],tp1,tp2,ret;
	for(tp1=1;tp1<=c_tp1;tp1++)rt1[tp1]=c_rt1[tp1],c_rt1[tp1]=t[c_rt1[tp1]].ls;
	for(tp2=1;tp2<=c_tp2;tp2++)rt2[tp2]=c_rt2[tp2],c_rt2[tp2]=t[c_rt2[tp2]].ls;
	ret=q_rank(t[id1].ls,t[id2].ls,l,mid,po);
	if(po<=mid+1)return ret;
	for(int i=1;i<tp1;i++)c_rt1[i]=t[rt1[i]].rs;
	for(int i=1;i<tp2;i++)c_rt2[i]=t[rt2[i]].rs;
	return ret+q_rank(t[id1].rs,t[id2].rs,mid+1,r,po);
}
int q_kth(int id1,int id2,int l,int r,int k){
	if(l==r)return l;
	int num=t[t[id2].ls].siz-t[t[id1].ls].siz,mid=(l+r)>>1;
	for(int i=1;i<=c_tp1;i++)num-=t[t[c_rt1[i]].ls].siz;
	for(int i=1;i<=c_tp2;i++)num+=t[t[c_rt2[i]].ls].siz;
	if(num>=k){
		for(int i=1;i<=c_tp1;i++)c_rt1[i]=t[c_rt1[i]].ls;
		for(int i=1;i<=c_tp2;i++)c_rt2[i]=t[c_rt2[i]].ls;
		return q_kth(t[id1].ls,t[id2].ls,l,mid,k);
	}
	else {
		for(int i=1;i<=c_tp1;i++)c_rt1[i]=t[c_rt1[i]].rs;
		for(int i=1;i<=c_tp2;i++)c_rt2[i]=t[c_rt2[i]].rs;
		return q_kth(t[id1].rs,t[id2].rs,mid+1,r,k-num);
	}
}
void modify(int x,int po,int v){
	for(;x<=n;x+=(x&-x))insert(c_rt[x],0,1,lxs,po,v);
}
void Query(int l,int r){
	for(c_tp1=0;l;l-=(l&-l))c_rt1[++c_tp1]=c_rt[l];
	for(c_tp2=0;r;r-=(r&-r))c_rt2[++c_tp2]=c_rt[r];
}
#define query(l,r) Query(l-1,r)
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read(),lsh[++lxs]=a[i];
	for(int i=1;i<=m;i++){
		q[i].type=read(),q[i].l=read();
		if(q[i].type^3){
			q[i].r=read(),q[i].k=read();
			if(q[i].type^2)lsh[++lxs]=q[i].k;
		}
		else q[i].k=read(),lsh[++lxs]=q[i].k;
	}
	sort(lsh+1,lsh+1+lxs),lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
	for(int i=1;i<=n;i++)
		build(root[i],root[i-1],1,lxs,lower_bound(lsh+1,lsh+1+lxs,a[i])-lsh,1);
	for(int i=1;i<=m;i++){
		if(q[i].type==1){
			int po=lower_bound(lsh+1,lsh+1+lxs,q[i].k)-lsh;query(q[i].l,q[i].r);
			printf("%d\n", q_rank(root[q[i].l-1],root[q[i].r],1,lxs,po)+1);
		}
		else if(q[i].type==2){
			query(q[i].l,q[i].r);
			printf("%d\n", lsh[q_kth(root[q[i].l-1],root[q[i].r],1,lxs,q[i].k)]);
		}
		else if(q[i].type==3){
			int po1=lower_bound(lsh+1,lsh+1+lxs,a[q[i].l])-lsh;
			int po2=lower_bound(lsh+1,lsh+1+lxs,a[q[i].l]=q[i].k)-lsh;
			modify(q[i].l,po1,-1),modify(q[i].l,po2,1);
		}
		else if(q[i].type==4){
			int po=lower_bound(lsh+1,lsh+1+lxs,q[i].k)-lsh;query(q[i].l,q[i].r);
			int rnk=q_rank(root[q[i].l-1],root[q[i].r],1,lxs,po);query(q[i].l,q[i].r);
			printf("%d\n", lsh[q_kth(root[q[i].l-1],root[q[i].r],1,lxs,rnk)]);
		}
		else {
			int po=lower_bound(lsh+1,lsh+1+lxs,q[i].k)-lsh;query(q[i].l,q[i].r);
			int rnk=q_rank(root[q[i].l-1],root[q[i].r],1,lxs,po+1);query(q[i].l,q[i].r);
			printf("%d\n", lsh[q_kth(root[q[i].l-1],root[q[i].r],1,lxs,rnk+1)]);
		}
	}
	return 0;
}
