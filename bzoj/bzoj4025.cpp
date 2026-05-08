//https://www.cnblogs.com/phile/p/4533415.html
//https://blog.csdn.net/popoqqq/article/details/45671813
#include<bits/stdc++.h>
#include<vector>
#define vit vector<edge>::iterator
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct union_find_sets{
	#define _ 1000005
	int fa[_],a[_],rnk[_];
	int stk[4000005],top;
	int find(int x){for(;fa[x]!=x;x=fa[x]);return x;}
	int dis(int x){
		int ret=0;for(;fa[x]!=x;x=fa[x])ret^=a[x];return ret;
	}
	void Union(int x,int y,int v){
		//x=find(x),y=find(y);
		if(rnk[x]>rnk[y])x^=y^=x^=y;
		if(rnk[y]==rnk[x])
			stk[++top]=-y,rnk[y]++;
		fa[x]=y,a[x]=v,stk[++top]=x;
	}
	void Back(int x){
		for(;top>x;top--){
			if(stk[top]<0)rnk[-stk[top]]--;
			else fa[stk[top]]=stk[top],a[stk[top]]=0;
		}
	}
}bcj;
int n,m,T;
struct edge{int u,v,st,ed;}tmp;
vector<edge> v;
void cdq(vector<edge> &vec,int st,int ed){
	int mid=(st+ed)>>1,temp=bcj.top;
	vector<edge> lv,rv;vit i;
	for(i=vec.begin();i!=vec.end();i++){
		if(i->st==st&&i->ed==ed){
			int x=bcj.find(i->u),y=bcj.find(i->v);
			int v=bcj.dis(i->u)^bcj.dis(i->v)^1;
			if(x!=y)bcj.Union(x,y,v);
			else if(v&1)goto no;
		}
		else if(i->ed<=mid)lv.push_back(*i);
		else if(i->st> mid)rv.push_back(*i);
		else {
			lv.push_back((edge){i->u,i->v,i->st, mid });
			rv.push_back((edge){i->u,i->v,mid+1,i->ed});
		}
	}
	if(st==ed)puts("Yes");
	else cdq(lv,st,mid),cdq(rv,mid+1,ed);
	bcj.Back(temp);
	return;no:
	for(int i=st;i<=ed;i++)puts("No");
	bcj.Back(temp);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),T=read(),bcj.top=0;
	for(int i=1;i<=n;i++)bcj.fa[i]=i;
	for(int i=1;i<=m;i++){
		tmp.u=read(),tmp.v=read();
		tmp.st=read()+1,tmp.ed=read();
		if(tmp.st<=tmp.ed)v.push_back(tmp);
	}
	bcj.top=0;
	cdq(v,1,T);
	return 0;
}
