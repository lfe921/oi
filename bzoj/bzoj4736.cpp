//https://blog.csdn.net/w_yqts/article/details/78867318
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace LCT{
	struct Splay{
		int ch[2],fa;
		int len,sum;//这条边的长度,总路程. 
		int temp,mnpo;//温度,温度最低的边的编号. 
		bool rev;//翻转标记. 
	}s[400005];
	#define ls s[x].ch[0]
	#define rs s[x].ch[1]
	void debug(int n){
		cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[i].fa<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[i].len<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[i].ch[0]<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[i].ch[1]<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[s[i].ch[0]].len<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[s[i].ch[1]].len<<" ";cout<<endl;
		for(int i=1;i<=n;i++)cout<<s[i].sum<<" ";cout<<endl;
		cout<<endl;
	}
	bool isroot(int x){
		return s[s[x].fa].ch[0]!=x&&s[s[x].fa].ch[1]!=x;
	}
	void pushdown(int x){
		if(!s[x].rev)return;
		s[ls].rev^=1,s[rs].rev^=1;
		s[x].rev=0,ls^=rs^=ls^=rs;
	}
	void Pushdown(int x){
		if(!isroot(x))Pushdown(s[x].fa);pushdown(x);
	}
	void update(int x){
		s[x].mnpo=x;
		if(s[s[ls].mnpo].temp<s[s[x].mnpo].temp)s[x].mnpo=s[ls].mnpo;
		if(s[s[rs].mnpo].temp<s[s[x].mnpo].temp)s[x].mnpo=s[rs].mnpo;
		s[x].sum=s[ls].sum+s[rs].sum+s[x].len;
	}
	void rotate(int x){
		int y=s[x].fa,yy=s[y].fa;
		bool S=(s[y].ch[0]!=x);
		if(!isroot(y))s[yy].ch[s[yy].ch[1]==y]=x;
		s[y].ch[S]=s[x].ch[!S],s[x].ch[!S]=y;
		s[s[y].ch[S]].fa=y,s[y].fa=x,s[x].fa=yy;
		update(y),update(x);
	}
	void splay(int x){
		Pushdown(x);
		for(int y,yy;!isroot(x);rotate(x)){
			y=s[x].fa,yy=s[y].fa;
			if(!isroot(y)){
				((s[yy].ch[0]==y)^(s[y].ch[0]==x))?rotate(x):rotate(y);
			}
		}
	}
	void access(int x){
		for(int t=0;x;update(x),x=s[x].fa)splay(x),s[x].ch[1]=t,t=x;
	}
	void makeroot(int x){access(x);splay(x);s[x].rev^=1;}
	void link(int x,int y){makeroot(x);s[x].fa=y;}
	void cut(int x,int y){
		makeroot(x);access(y);splay(y);
		s[x].fa=0,s[y].ch[0]=0,update(y);
	}
	int query(int x,int y){
		makeroot(x);access(y);splay(y);return s[y].mnpo;
	}
	int query_sum(int x,int y){
		makeroot(x);access(y);splay(y);return s[y].sum;
	}
}
using namespace LCT;
int n,m,fa[400005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
char ss[2];
struct edge{int u,v;}e[400005];
int main(){
//	freopen("data.in","r",stdin);
	n=read(),m=read();
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=0;i<=n;i++)s[i].temp=2147483647;
	for(int id,u,v;m--;){
	//	debug(n<<1);
		scanf("%s", ss);
		if(ss[0]=='f'){
			id=read()+1+n,fa[id]=id;
			e[id].u=read()+1,e[id].v=read()+1;
			s[id].temp=read(),s[id].len=read();
			if(find(e[id].u)==find(e[id].v)){
			//	cout<<"case1"<<endl;
				int Id=query(e[id].u,e[id].v);
				if(s[id].temp>s[Id].temp){
					s[Id].temp=2147483647,s[id].mnpo=id;
					cut(Id,e[Id].u),cut(Id,e[Id].v);
					link(e[id].u,id),link(e[id].v,id);
				}
			}
			else {
			//	cout<<"case2"<<endl;
				s[id].mnpo=id;
				link(e[id].u,id),fa[fa[e[id].u]]=id;
				link(e[id].v,id),fa[fa[e[id].v]]=id;
			}
		}
		else if(ss[0]=='m'){
		//	cout<<"case3"<<endl;
			u=read()+1,v=read()+1;
			if(find(u)==find(v))
				printf("%d\n", query_sum(u,v));
			else puts("-1");
		}
		else {
		//	cout<<"case4"<<endl;
			id=read()+1+n,s[id].len=read();
			splay(id),update(id);
		}
	}
	return 0;
}
