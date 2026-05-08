#include<iostream>
#include<cstdio>
#define foor(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
#define maxn 100005
using namespace std;
int ls[maxn],rs[maxn],power[maxn],dis[maxn],f[maxn];
int findfa(int x){
	return x==f[x]?x:f[x]=findfa(f[x]);
}
int merge(int x,int y){
	if(x==0||y==0)return x+y;
	if(power[x]<power[y])swap(x,y);
	rs[x]=merge(rs[x],y);
	f[rs[x]]=x;
	if(rs[x]==0)dis[x]=0;
	else dis[x]=dis[rs[x]]+1;
	if(dis[ls[x]]<dis[rs[x]])swap(ls[x],rs[x]);
	return x;
}
int n,m,x,y,root,fx,fy,retx,rety;
int main(){
	while(scanf("%d", &n)!=EOF){
		foor(i,1,n)scanf("%d", &power[i]);
		foor(i,1,n)ls[i]=rs[i]=0,f[i]=i;
		scanf("%d", &m);
		while(m--){
			scanf("%d%d", &x, &y);
			int fx=findfa(x),fy=findfa(y);
			if(fx==fy){printf("-1\n");continue;}
			power[fx]/=2;
			root=merge(ls[fx],rs[fx]);
			ls[fx]=0;rs[fx]=0;
			retx=merge(root,fx);
			power[fy]/=2;
			root=merge(ls[fy],rs[fy]);
			ls[fy]=0;rs[fy]=0;
			rety=merge(root,fy);
			root=merge(retx,rety);
			f[retx]=f[rety]=root;
			printf("%d\n", power[root]);
		}
	}
	return 0;
}
