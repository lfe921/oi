#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m;ll ans;
namespace BCJ{
	int fa[100005];
	ll siz[100005];
	int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
	void merge(int x,int y){
	//	cout<<"union_"<<x<<" "<<y<<endl;
		x=find(x),y=find(y);
		if(x!=y)fa[x]=y,siz[y]+=siz[x];
	}
}
using namespace BCJ;
set<int> mp[100005];
set<int>::iterator it;
int q[100005],hd,tl;
bool vis[100005];
int main(){
//	freopen("data.in","r",stdin);
	n=read(),m=read();
	for(int i=1;i<=n;i++)fa[i]=i,siz[i]=1;
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),mp[u].insert(v);
	for(int i=1;i<=n;i++){
		for(it=mp[i].begin();it!=mp[i].end();it++){
			if(mp[*it].find(i)!=mp[*it].end())merge(i,*it);
		}
	}
	for(int i=1;i<=n;i++)if(mp[i].size()>1){
		int tmp=(*mp[i].begin());
		for(it=mp[i].begin(),it++;it!=mp[i].end();it++){
			merge((*it),tmp);
		}
	}
	for(int i=1;i<=n;i++)if(siz[find(i)]>1)
		vis[i]=1,q[++tl]=i;
	for(int x;hd!=tl;){
		x=q[++hd];
		for(it=mp[x].begin();it!=mp[x].end();it++){
			merge(x,(*it));
			if(!vis[*it])vis[*it]=1,q[++tl]=(*it);
		}
	}
	for(int i=1;i<=n;i++)if(find(i)==i){
		if(siz[i]==1)ans+=mp[i].size();
		else ans+=siz[i]*(siz[i]-1);
	}
	printf("%lld\n", ans);
	return 0;
}
