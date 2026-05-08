#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[100005],root;
namespace Treap{
	struct treap{
		int ls,rs;//ls中是>now的.  
		int val;//权值.  
		int rnd;//随机值.  
		int siz;//子树大小. 
		int tag;//是否反转.  
	}t[100005];
	#define lson t[id].ls
	#define rson t[id].rs
	void update(int id){
		t[id].siz=t[lson].siz+t[rson].siz+1;
	}
	void pushdown(int id){
		if(!t[id].tag)return;
		if(lson)t[lson].tag^=1;
		if(rson)t[rson].tag^=1;
		swap(lson,rson);t[id].tag=0;
	}
	int merge(int id1,int id2){
		if((!id1)||(!id2))return id1+id2;
		if(t[id1].rnd<t[id2].rnd){
			pushdown(id1);
			t[id1].rs=merge(t[id1].rs,id2);
			update(id1);return id1;
		}
		else {
			pushdown(id2);
			t[id2].ls=merge(id1,t[id2].ls);
			update(id2);return id2;
		}
	}
	#define MP make_pair
	pair<int,int> split(int id,int k){//分成1-k,k+1-siz 
		if(!id)return MP(0,0);pushdown(id);
		if(k==t[lson].siz  )return t[id].rs=0,update(id),MP(lson,id);
		if(k==t[lson].siz+1)return t[id].ls=0,update(id),MP(id,rson);
		if(k<t[lson].siz){
			pair<int,int> tmp=split(lson,k);
			lson=tmp.second,update(id);
			return MP(tmp.first,id);
		}
		else {
			pair<int,int> tmp=split(rson,k-t[lson].siz-1);
			rson=tmp.first,update(id);
			return MP(tmp.second,id);
		}
	}
}
using namespace Treap;
//--------离散化--------// 
struct L_S_H{int id,v;}lsh[100005];
bool cmp(L_S_H A,L_S_H B){
	return A.v==B.v?A.id<B.id:A.v<B.v;
}
//--------离散化--------//
void out(int id){
	if(!id)return;
	cout<<id<<" pos:"<<t[id].val<<" v:"<<t[id].rnd<<" siz:"<<t[id].siz<<"; to "<<t[t[id].ls].val<<" & "<<t[t[id].rs].val<<endl;
	out(t[id].ls),out(t[id].rs);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();for(int i=1;i<=n;i++)
		a[i]=read(),lsh[i]=(L_S_H){i,a[i]};
	sort(lsh+1,lsh+1+n,cmp);
	for(int i=1;i<=n;i++)a[lsh[i].id]=i;
	for(int i=1;i<=n;i++)
		t[i]=(treap){0,0,i,a[i],1,0},root=merge(root,i);
//	out(root);
	for(int i=1,l,r;i<=n;i++){
		pushdown(root);
		printf("%d ", t[t[root].ls].siz+i);
		l=t[root].ls,r=t[root].rs;
		t[root].ls=t[root].rs=0;
		t[l].tag^=1,root=merge(l,r);
	}
	return 0;
}
