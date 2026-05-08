//水题,难点是想到压位.  
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
const int _all=(1<<30)-1;
struct seg_tree{
	int l,r,ctn0,ctn1,tag;
	//ctn:continuous,连续的.  
}s[4000005];
void pushdown(int id){
	int lid=id<<1,rid=lid|1;
	s[lid].ctn0=s[lid].ctn1=s[lid].tag=s[id].tag;
	s[rid].ctn0=s[rid].ctn1=s[rid].tag=s[id].tag;
	s[id].tag=-1;
}
void update(int id){
	int lid=id<<1,rid=lid|1;
	s[id].ctn0=s[lid].ctn0|s[rid].ctn0;
	s[id].ctn1=s[lid].ctn1&s[rid].ctn1;
}
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r;
	if(l==r){
		s[id].ctn0=s[id].ctn1=0;
		s[id].tag=-1;return;
	}
	int mid=(l+r)>>1;
	build(id<<1,l,mid);
	build(id<<1|1,mid+1,r);
	update(id);
}
int query(int id,int po){
	if(s[id].l==s[id].r)return s[id].ctn0;
	if(s[id].tag!=-1)pushdown(id);
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=po)return query(id<<1,po);
	else return query(id<<1|1,po);
}
int Q_ctn0(int id,int mnpo){
	if(s[id].ctn0==0)return -1;
	if(s[id].l==s[id].r)return s[id].l;
	if(s[id].tag!=-1)pushdown(id);
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=mnpo){
		int tmp=Q_ctn0(id<<1,mnpo);
		return (tmp==-1)?Q_ctn0(id<<1|1,mnpo):tmp;
	}
	else return Q_ctn0(id<<1|1,mnpo);
}
int Q_ctn1(int id,int mnpo){
	if(s[id].ctn1==_all)return -1;
	if(s[id].l==s[id].r)return s[id].l;
	if(s[id].tag!=-1)pushdown(id);
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=mnpo){
		int tmp=Q_ctn1(id<<1,mnpo);
		return (tmp==-1)?Q_ctn1(id<<1|1,mnpo):tmp;
	}
	else return Q_ctn1(id<<1|1,mnpo);
}
void modify(int id,int po,int v){
	if(s[id].l==s[id].r){
		s[id].ctn0+=v,s[id].ctn1+=v;return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(s[id].tag!=-1)pushdown(id);
	if(mid>=po)modify(id<<1,po,v);
	else modify(id<<1|1,po,v);
	update(id);
}
void  modify(int id,int l,int r,int v){
	if(s[id].l==l&&s[id].r==r){
		s[id].ctn0=s[id].ctn1=s[id].tag=v;return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(s[id].tag!=-1)pushdown(id);
	if(mid>=r)modify(id<<1,l,r,v);else
	if(mid<l)modify(id<<1|1,l,r,v);else
	modify(id<<1,l,mid,v),modify(id<<1|1,mid+1,r,v);
	update(id);
}
void mdf_add(int po,int v){
	if(query(1,po)+v<=_all)modify(1,po,v);
	else {
		modify(1,po,v-(_all+1));
		/*
		写modify(1,po,v-(all+1))的原因: 
		(假设3位压一起)  
		  1 0 1
		  0 1 1
		      +
		_______
		1 0 0 0
		->0 0 0
		
		0 1 1 - 1 0 0 0(all+1) = -1 0 1
		
		  1 0 1
		  1 0 1
		      -
		_______
		  0 0 0
		->0 0 0
		*/
		int tmp=Q_ctn1(1,po+1);
		if(tmp!=po+1)modify(1,po+1,tmp-1,0);
		modify(1,tmp,1);//从tmp-1块的最后一项加上来的1.  
	}
}
void mdf_del(int po,int v){
	if(query(1,po)-v>=0)modify(1,po,-v);
	else {
		modify(1,po,(_all+1)-v);
		int tmp=Q_ctn0(1,po+1);
		if(tmp!=po+1)modify(1,po+1,tmp-1,_all);
		modify(1,tmp,-1);
	}
}
void change(int x,int y,int weinum){
	if(x>0){
		mdf_add(weinum,(x<<(y-weinum*30))&_all);//在这个区间的. 
		mdf_add(weinum+1,x>>(30-(y-weinum*30)));//在下一个区间的.  
	}
	else {x=-x;
		mdf_del(weinum,(x<<(y-weinum*30))&_all);
		mdf_del(weinum+1,x>>(30-(y-weinum*30)));
	}
}
int main(){
//	freopen("test.in","r",stdin);
	int n=read(),op,x,y,weinum;
	build(1,0,1000000);
	for(read(),read(),read();n--;){
		op=read(),x=read();
		if(op==1){
			y=read(),weinum=y/30,change(x,y,weinum);
		}
		else {
			y=x/30,putchar((query(1,y)&(1<<(x-y*30)))?'1':'0'),puts("");
		}
	}
	return 0;
}
