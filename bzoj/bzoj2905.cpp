#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int max(const int &x,const int &y){return x>y?x:y;}
inline int updmx(int &x,int y){return x>y?0:x=y,1;}
char S[300005];int len;
namespace Graph{
	int head[20005],eot;
	struct edge{
		int t,nxt;
	}e[600005];
	void add(int u,int v){
		e[++eot]=(edge){v,head[u]};head[u]=eot;
	}
}
using namespace Graph;
namespace AC_Automation{
	int ch[300005][26],fail[300005],sz;
	void insert(int id){
		len=strlen(S);
		for(int i=0,now=0;i<len;i++){
			if(!ch[now][S[i]-'a'])ch[now][S[i]-'a']=++sz;
			now=ch[now][S[i]-'a'],add(id,now);
		}
	}
	int q[300005],hd,tl;
	void build(){
		hd=1,tl=0,fail[0]=-1;
		for(int i=0;i<26;i++)if(ch[0][i])
			fail[ch[0][i]]=0,q[++tl]=ch[0][i];
		for(;hd<=tl;)for(int x=q[hd++],i=0;i<26;i++){
			if(ch[x][i]){
				fail[ch[x][i]]=ch[fail[x]][i];
				q[++tl]=ch[x][i];
			}
			else ch[x][i]=ch[fail[x]][i];
		}
	}
	int to[300005],Nxt[300005];
	int idx,in[300005],out[300005];
	void build_Graph(){
		for(int i=1;i<=sz;i++)
			Nxt[i]=to[fail[i]],to[fail[i]]=i;
	}
	void dfs(int x){
		in[x]=++idx;
		for(int i=to[x];i;i=Nxt[i])dfs(i);
		out[x]=idx;
	}
}
using namespace AC_Automation;
int n,w[20005],ans;
struct Segment_Tree{
	int mx[1200005];
	#define lid id<<1,l,mid
	#define rid id<<1|1,mid+1,r
	void build(int id,int l,int r){
		mx[id]=0;if(l==r)return;
		int mid=(l+r)>>1;build(lid);build(rid);
	}
	void modify(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){updmx(mx[id],v);return;}
		int mid=(l+r)>>1;
		if(mid>=mr)modify(lid,ml,mr,v);	else
		if(mid<ml)modify(rid,ml,mr,v);	else
		modify(lid,ml,mid,v),modify(rid,mid+1,mr,v);
	}
	int query(int id,int l,int r,int po){
		if(l==r)return mx[id];int mid=(l+r)>>1;
		if(mid>=po)return max(mx[id],query(lid,po));
		else return max(mx[id],query(rid,po));
	}
}c;
int main(){
	for(int T=read();T--;printf("%d\n", ans)){
		n=read(),ans=idx=0;
		for(int i=1;i<=n;i++){
			scanf("%s", S),w[i]=read();
			if(!w[i])i--,n--;else insert(i);
		}
		build(),build_Graph();
		dfs(0),c.build(1,1,idx);
		for(int i=1,j,tmp;i<=n;i++){
			for(j=head[i],tmp=0;j;j=e[j].nxt)
				updmx(tmp,c.query(1,1,idx,in[e[j].t]));
			tmp+=w[i],updmx(ans,tmp);
			c.modify(1,1,idx,in[e[head[i]].t],out[e[head[i]].t],tmp);
		}
		for(int i=0,j;i<=sz;i++)
			for(fail[i]=to[i]=j=0;j<26;j++)ch[i][j]=0;
		eot=sz=0;for(int i=1;i<=n;i++)head[i]=0;
	}
	return 0;
}
