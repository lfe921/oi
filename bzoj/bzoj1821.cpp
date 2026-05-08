#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#define maxn 1000
using namespace std;
int n,k;
struct edge{
	int x,y;double d;
}e[1000005];
bool cmp(edge A,edge B){return A.d<B.d;} 
int fa[maxn],x[maxn],y[maxn],tot;
int findfa(int x){return fa[x]==x?x:fa[x]=findfa(fa[x]);}
void add(int f,int t){
	double length=sqrt((x[f]-x[t])*(x[f]-x[t])+(y[f]-y[t])*(y[f]-y[t]));
	e[++tot].x=f;
	e[tot].y=t;
	e[tot].d=length;
}
int main(){
	scanf("%d%d", &n, &k);
	for(int i=1;i<=n;i++)scanf("%d%d", &x[i], &y[i]);
	for(int i=1;i<n;i++)
		for(int j=i+1;j<=n;j++)
			add(i,j);
	sort(e+1,e+1+tot,cmp);
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=tot;i++){
		if(findfa(e[i].x)!=findfa(e[i].y)){
			if(n>k){
				n--;
				fa[findfa(e[i].x)]=findfa(e[i].y);
			} 
			else{
				printf("%.2f\n", e[i].d);
				return 0;
			}
		}
	}
}
