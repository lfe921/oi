#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define maxn 1005
#define inf 1e9+7
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(;  isdigit(ch); ch=getchar())  x=x*10+ch-'0';
	return x*f;
}
int s,p,head[maxn],tot,x[maxn],y[maxn],cnt;
bool vis[maxn];
double dis[maxn],d[maxn][maxn],ans[maxn];
void prim(){
	int now=-1;double minn=inf;
	rep(i,1,p){
	//	cout<<dis[i]<<" ";
		if(dis[i]<minn&&!vis[i])
		minn=dis[i],now=i;
	}//cout<<endl;
	if(now==-1)return;
	vis[now]=1;ans[++cnt]=minn;
	rep(i,1,p)if(!vis[i]&&dis[i]>d[now][i])
	dis[i]=d[now][i];
}
int main(){
	s=read(),p=read();
	rep(i,1,p)x[i]=read(),y[i]=read();
    rep(i,1,p-1)rep(j,i+1,p){
        double xx=(x[i]-x[j])*(x[i]-x[j]);
		double yy=(y[i]-y[j])*(y[i]-y[j]);
        d[i][j]=d[j][i]=sqrt(xx+yy);//cout<<i<<" "<<j<<" "<<d[i][j]<<endl;
    }
	rep(i,1,p)dis[i]=inf;dis[1]=0.00;
//	rep(i,1,p)cout<<dis[i]<<" ";
	rep(i,1,p)prim();
	sort(ans+1,ans+1+cnt);
	printf("%.2lf", ans[p-s+1]);
}
