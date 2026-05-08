#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,head[55],eot;
struct edge{
	int t,nxt;
}e[105];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
double c[55][55],f[55][55],g[55],h[55];
//f[i][j]的j是指从i这个点到根(1)的最大删除时间在i子树中所有删除时间的相对位置
int dfs(int x,int pa){
	int siz=1;f[x][0]=1;
	for(int i=head[x],Siz;i;i=e[i].nxt){
		if(e[i].t==pa)continue;Siz=dfs(e[i].t,x);
		memset(g,0,sizeof(g));memset(h,0,sizeof(h));
		for(int j=0;j<=Siz;j++){
			for(int k=0;k<j;k++)
				if(k<=j)g[j]+=f[e[i].t][k]/2.00;//考虑最后割edge(x,e[i].t)，50%的概率
			g[j]+=f[e[i].t][j]*((double)Siz-j);//考虑将割edge(x,e[i].t)的时间放在哪里
			//注意：此时由于f[e[i].t][j]->j = g[j]->j，于是割edge(x,e[i].t)已经被删除，所以不用/2 
		}
		for(int j=0;j<siz;j++)for(int k=0;k<=Siz;k++){
			h[j+k]+=f[x][j]*g[k]*c[j+k][j]*c[siz+Siz-j-k-1][siz-j-1];//考虑删边的顺序 
		}
		siz+=Siz;for(int j=0;j<siz;j++)f[x][j]=h[j];
	}
	return siz;
}
int main(){
	n=read();double fac=1.00;
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	for(int i=0,j;i<=n;i++)
		for(c[i][0]=j=1;j<=i;j++)
			c[i][j]=c[i-1][j]+c[i-1][j-1];
	for(int i=1;i<n;i++)fac*=i;
	for(int i=1;i<=n;i++){
		dfs(i,0);printf("%.7lf\n", f[i][n-1]/fac);
	}
	return 0;
}
