#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,Head[600005],eot;
struct edge{
	int t,nxt;
}e[1200005];
void add(int u,int v){
//	cout<<u<<" "<<v<<endl;
	e[++eot]=(edge){v,Head[u]};Head[u]=eot;
}
struct node{
	int a,b,c,d;
}cz[300005];
#define pii pair<int,int>
#define MP make_pair
namespace Hash_Set{
	struct List {
		int x,y,val;List *next;
		List(int _,int __,List *___):x(_),y(__),val(0),next(___) {}
	}*head[3001][3001];
	int& Hash(int x,int y) {
		int pos1=x%3001,pos2=y%3001;List *temp;
		for(temp=head[pos1][pos2];temp;temp=temp->next)
			if(temp->x==x&&temp->y==y)return temp->val;
		return (head[pos1][pos2]=new List(x,y,head[pos1][pos2]))->val;
	}
}
pii _hash[600005];
int tot;
int Hash(int x,int y) {
	int &val=Hash_Set::Hash(x,y);
	if(!val)_hash[val=++tot]=make_pair(x,y);//,cout<<x<<" "<<y<<endl;
	return val;
}
//map<pii,int> mp;
//pii Mp[600005];
vector<int> v[600005];
bool vis[600005];
int q[600005],hd,tl,Clock=-1;
void bfs(){
	for(int x;hd!=tl;){
		x=q[++hd];
		for(int i=Head[x];i;i=e[i].nxt){
			if(!vis[e[i].t])
				vis[e[i].t]=1,q[++tl]=e[i].t;
		}
		if(_hash[x].first==1)
			Clock=max(Clock,_hash[x].second);
	}
}
pii ans[600005];
int top;
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++){
		cz[i].a=read(),cz[i].b=read();
		cz[i].c=read(),cz[i].d=read();
		v[cz[i].a].push_back(cz[i].c);
		v[cz[i].b].push_back(cz[i].d);
	//	if(!Hash(cz[i].a,cz[i].c))
	//		mp[MP(cz[i].a,cz[i].c)]=++tot,Mp[tot]=MP(cz[i].a,cz[i].c);//,cout<<cz[i].a<<" "<<cz[i].c<<endl;
	//	if(!Hash(cz[i].b,cz[i].d))
	//		mp[MP(cz[i].b,cz[i].d)]=++tot,Mp[tot]=MP(cz[i].b,cz[i].d);//,cout<<cz[i].b<<" "<<cz[i].d<<endl;
		add(Hash(cz[i].b,cz[i].d),Hash(cz[i].a,cz[i].c));
	}
//	cout<<endl;
//	for(int i=1;i<=tot;i++)cout<<Mp[i].first<<" ";cout<<endl;
//	for(int i=1;i<=tot;i++)cout<<Mp[i].second<<" ";cout<<endl;
//	cout<<endl;
	for(int i=1;i<=n;i++){
		sort(v[i].begin(),v[i].end());
		for(int j=1;j<(signed)v[i].size();j++)
			if(v[i][j]!=v[i][j-1])
				add(Hash(i,v[i][j]),Hash(i,v[i][j-1]));
	}
	for(int i=0;i<(signed)v[n].size();i++){
		int id=Hash(n,v[n][i]);
		if(vis[id])continue;
		vis[id]=1,q[++tl]=id;
		bfs();
		ans[++top]=MP(v[n][i],Clock);
	//	cout<<id<<" "<<Clock<<endl;
	}
	ans[0].second=-1;
	for(int k=read(),x;k--;){
		x=read();
		printf("%d\n", (lower_bound(ans+1,ans+1+top,MP(x,2147483647))-1)->second);
	}
	return 0;
}
