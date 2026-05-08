#include<bits/stdc++.h>
#define _ 200005
#define setit set<int>::iterator
using namespace std;
int n,limit;long long ans;
set<int> st[_];
struct ldy{
	int last,tot;
	int ch[_][26],fa[_],len[_];
	void extend(int id,int x){
		int p=last,np=++tot;last=np;
		len[np]=len[p]+1;st[np].insert(id);
		for(;p&&!ch[p][x];p=fa[p])ch[p][x]=np;
		if(!p){fa[np]=1;return;}
		int q=ch[p][x];
		if(len[q]==len[p]+1)fa[np]=q;
		else {
			int nq=++tot;
			memcpy(ch[nq],ch[q],sizeof(ch[q]));
			fa[nq]=fa[q],fa[q]=fa[np]=nq,len[nq]=len[p]+1;
			for(;p&&ch[p][x]==q;p=fa[p])ch[p][x]=nq;
		}
	}
}ldy;
int head[_],eot;
struct edge{
	int t,nxt;
}e[_];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
bool ok[_];
void dfs(int x){
	for(int i=head[x];i;i=e[i].nxt){
		dfs(e[i].t);
		for(setit it=st[e[i].t].begin();it!=st[e[i].t].end();it++)
			st[x].insert(*it);
	}
	ok[x]=(signed)st[x].size()>=limit;
}
string ss[_];
int main(){
	scanf("%d%d", &n, &limit);ldy.tot=ldy.last=1;
	for(int i=1;i<=n;i++){
		cin>>ss[i];int l=ss[i].length();ldy.last=1;
		for(int j=0;j<l;j++)ldy.extend(i,ss[i][j]-'a');
	}
	for(int i=1;i<=ldy.tot;i++)if(ldy.fa[i])add(ldy.fa[i],i);
	dfs(1);
	for(int i=1,now=1;i<=n;i++,ans=0,now=1){
		int l=ss[i].length();
		for(int j=0;j<l;j++){
			now=ldy.ch[now][ss[i][j]-'a'];
			for(;!ok[now];now=ldy.fa[now]);
			ans+=ldy.len[now];
		}
		printf("%lld ", ans);
	}
	return puts(""),0;
}
/*
3 1
abc
a
ab
*/
