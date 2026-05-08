#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[305],eot,out[305];
struct edge{
	int t,nxt;
}e[100005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
int from[305][305],fromtop[305];
bool vis[305];
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read(),flag=1;T--;flag=1){
		n=read(),m=read(),eot=0;
		memset(out,0,sizeof(out));
		memset(head,0,sizeof(head));
		memset(fromtop,0,sizeof(fromtop));
		for(int i=1,u,v;i<=m;i++){
			u=read()+1,v=read()+1,add(u,v);
			out[u]++,from[v][++fromtop[v]]=u;
		}
	//	for(int i=1;i<=n;i++)cout<<fromtop[i]<<" ";cout<<endl;
		for(int i=1;i<=n;i++)if(fromtop[i]>1){
			memset(vis,0,sizeof(vis));
		//	cout<<from[i][1]<<": ";
			for(int p=head[from[i][1]];p;p=e[p].nxt)vis[e[p].t]=1;//,cout<<e[p].t<<" ";cout<<endl;
			for(int j=2;j<=fromtop[i];j++){
				if(out[from[i][j]]!=out[from[i][1]]){
					flag=0;goto pause;//cout<<"case 1";
				}
				for(int p=head[from[i][j]];p;p=e[p].nxt){
					if(!vis[e[p].t]){flag=0;goto pause;}
				}
			}
		}
		pause:;puts(flag?"Yes":"No");
	}
	return 0;
}
