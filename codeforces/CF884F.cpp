#include<bits/stdc++.h>
#define ll unsigned int
#define rd(a) a=read()
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Min_Cost_Flow{
	int st,ed,head[1500],eot=1;
	struct edge{
		int t,nxt,f,c;
	}e[9000];
	void add(int u,int v,int f,int c){
		e[++eot]=(edge){v,head[u],f, c};head[u]=eot;
		e[++eot]=(edge){u,head[v],0,-c};head[v]=eot;
	}
	int from[1500],d[1500];
	#include<queue>
	queue<int> q;bool inq[1500];
	bool spfa(){
		memset(d,0x3f,sizeof(d));
		memset(inq,0,sizeof(inq));
		q.push(st),d[st]=0,inq[st]=1;
		for(int x;!q.empty();){
			x=q.front(),q.pop(),inq[x]=0;
			for(int i=head[x];i;i=e[i].nxt){
				if(d[e[i].t]>d[x]+e[i].c&&e[i].f){
					d[e[i].t]=d[x]+e[i].c,from[e[i].t]=i;
					if(!inq[e[i].t])q.push(e[i].t),inq[e[i].t]=1;
				}
			}
		}
		return d[ed]!=0x3f3f3f3f;
	}
	int Cost,Flow;
	pair<int,int> mcfx(){
		for(int tmp=0x3f3f3f3f;spfa();){
			for(int i=from[ed];i;i=from[e[i^1].t])tmp=min(tmp,e[i].f);
			for(int i=from[ed];i;i=from[e[i^1].t])e[i].f-=tmp,e[i^1].f+=tmp;
			Flow+=tmp,Cost+=tmp*d[ed];
		}
		return make_pair(Flow,Cost);
	}
}
using namespace Min_Cost_Flow;
int n,v[105],cnt[26],sum;char S[105];
int main(){
	n=read(),scanf("%s", S+1);
	for(int i=1;i<=n;i++)v[i]=read(),sum+=v[i];
	for(int i=1;i<=n;i++)cnt[S[i]-'a']++;
	st=0,ed=14*n+27;int mid=n>>1;
	for(int i=1;i<=26;i++)add(st,i,cnt[i-1],0);
	for(int i=1;i<=n;i++)add(26+i,ed,1,0);
	for(int i=0;i<26;i++){
		for(int j=1;j<=mid;j++){
			add(i+1,26+n+i*mid+j,1,0);
			add(26+n+i*mid+j,26+j,1,(S[j]-'a'==i)?0:v[j]);
			add(26+n+i*mid+j,27+n-j,1,(S[n-j+1]-'a'==i)?0:v[n-j+1]);
		}
	}
	printf("%d\n", sum-mcfx().second);
	return 0;
}
