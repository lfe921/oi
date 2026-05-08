/*我们把分治过程中遍历过的重心都连起来 上一层的重心链接下一层的重心 可以得到一棵新的树
下面我们开始讨论这棵新树

显然这棵树的高度不会超过O(logn)
然后我们每个节点开两个堆
第一个堆记录子树中所有节点到父亲节点的距离
第二个堆记录所有子节点的堆顶
那么一个节点的堆2中的最大和次大加起来就是子树中经过这个节点的最长链
然后我们最后开一个全局的堆，记录所有堆2中最大值和次大值之和
那么全局的堆顶就是答案*/
#include<bits/stdc++.h>
#define _ 100005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct PQ{//堆.  
	priority_queue<int> q,del;
	void Ins(int x){q.push(x);/*cout<<"st is gay "<<x<<endl;*/}
	void Del(int x){del.push(x);}
	int Top(){
	//	cout<<"\n XTCre "<<del.size()<<" "<<q.size()<<" "<<q.top()<<endl;
		for(;del.size()&&del.top()==q.top();del.pop())q.pop();/*,cout<<"wsy gay yny "<<del.size()<<" "<<q.size()<<endl;*/
	//	cout<<"return "<<q.top()<<endl;
		return q.top();
	}
	void Pop(){
		for(;del.size()&&del.top()==q.top();del.pop())q.pop();
		q.pop();
	}
	int Scp(){//second-top
		int ftp=Top();Pop();
		int ret=Top();Ins(ftp);
		return ret;
	}
	int Size(){return q.size()-del.size();}
}f[_],c[_],ans;
int n,m,eot,head[_];
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[_][20],dep[_];
void dfs(int x,int pa){
	dep[x]=dep[pa]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa)fa[e[i].t][0]=x,dfs(e[i].t,x);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int getdis(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)];}
int siz[_],mxsiz,sumsiz,zx,par[_];
bool vis[_];
void getsz(int x,int pa){
	siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa&&!vis[e[i].t])
			getsz(e[i].t,x),siz[x]+=siz[e[i].t];
	} 
}
void getzx(int x,int pa){
	int maxsiz=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa&&!vis[e[i].t]){
			getzx(e[i].t,x);
			maxsiz=max(maxsiz,siz[e[i].t]);
		}
	}
	maxsiz=max(maxsiz,sumsiz-siz[x]);
	if(mxsiz>maxsiz)mxsiz=maxsiz,zx=x;
}
void doit(int x,int pa,int papa){
	f[papa].Ins(getdis(x,par[papa]));
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa&&!vis[e[i].t])doit(e[i].t,x,papa);
	}
}
void Ist(PQ &s){
	if(s.Size()>1)ans.Ins(s.Top()+s.Scp());
}
void Dlt(PQ &s){
	if(s.Size()>1)ans.Del(s.Top()+s.Scp());
}
int dfz(int x,int pa){
//	cout<<x<<" "<<pa;
	getsz(x,0);
	mxsiz=n+1,zx=0,sumsiz=siz[x];
	getzx(x,0);
	int G=zx,tmp;par[G]=pa;
	doit(G,0,G);vis[G]=1;
	c[G].Ins(0);
//	cout<<"wxh ak ioi "<<endl;
	for(int i=head[G];i;i=e[i].nxt){
		if(vis[e[i].t])continue;
		tmp=dfz(e[i].t,G);
	//	cout<<"OwenOwl fuck vanilla 1 "<<x<<" "<<pa<<endl;
		c[G].Ins(f[tmp].Top());
	//	cout<<"OwenOwl fuck vanilla 2 "<<x<<" "<<pa<<endl;
	}
	Ist(c[G]);
//	cout<<"wxh ak ioi again "<<x<<" "<<pa<<endl;
	return G;
}
int cnt,x;bool co[_];
void white(int x){
	Dlt(c[x]);c[x].Del(0);Ist(c[x]);
	for(int i=x;par[i];i=par[i]){
		Dlt(c[par[i]]);
		if(f[i].Size())c[par[i]].Del(f[i].Top());
		f[i].Del(getdis(x,par[i]));
		if(f[i].Size())c[par[i]].Ins(f[i].Top());
		Ist(c[par[i]]);
	}
}
void black(int x){
	Dlt(c[x]);c[x].Ins(0);Ist(c[x]);
	for(int i=x;par[i];i=par[i]){
		Dlt(c[par[i]]);
		if(f[i].Size())c[par[i]].Del(f[i].Top());
		f[i].Ins(getdis(x,par[i]));
		if(f[i].Size())c[par[i]].Ins(f[i].Top());
		Ist(c[par[i]]);
	}
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1,0);	dfz(1,0);
	m=read(),cnt=n;char ss[5];
	while(m--){
		scanf("%s", ss);
		if(ss[0]=='G'){
			if(cnt<=1)printf("%d\n", cnt-1);
			else printf("%d\n", ans.Top());
		}
		else {
			x=read();
			if(!co[x]){cnt--;white(x);co[x]=1;}
			else {cnt++;black(x);co[x]=0;}
		}
	}
}
