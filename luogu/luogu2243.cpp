/*#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
#define maxn 100000000
int t,r,c;//r:行数 c:列数 
struct edge{
	int next,to,dis;
}a[500001];
int edgenum,head[500001];
void addedge(int f,int t,int d){
	a[++edgenum].next=head[f];
	a[edgenum].dis=d;
	a[edgenum].to=t;
	head[f]=edgenum;
}
int main(){
	scanf("%d", &t);
	while(t--){
		scanf("%d%d", &r, &c);
		for(int i=1;i<=r;i++)
	}
}*/
#include<iostream>
#include<cstdio>
#define maxx 2147483647
#define maxn 250002
using namespace std;
int n,m,s,a,b,c,tot,head[maxn],minn[maxn],push[maxn];
bool vis[maxn];
struct edge{
    int to,next,dis;
}e[1000002];
void add(int x,int y,int z){
    tot++;
    e[tot].next=head[x];
    e[tot].to=y;
    e[tot].dis=z;
    head[x]=tot;
    return;
}
void mmpadd(int x,int y,int z){
    add(x,y,z);
    add(y,x,z);
}
void go(){
    int h,t;
    t=1;
    h=0;
    vis[s]=1;
    push[1]=s;
    while(t>h){
        h++;
        int y=push[h];
        vis[y]=0;
        for(int i=head[y];i;i=e[i].next){
            if(minn[e[i].to]>minn[y]+e[i].dis){
                minn[e[i].to]=minn[y]+e[i].dis;
                if(vis[e[i].to]==0){
                    vis[e[i].to]=1;
                    t++;
                    push[t]=e[i].to;
                }
            }
        }
    }
}
int main(){
    scanf("%d", &s);
    while(s--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                char q;
                cin>>q;
                if(q=='/'){
                	mmpadd((i-1)*m+j+1,i*m+j,0);
                    mmpadd((i-1)*m+j,i*m+j+1,1);
                }
                else{
                	mmpadd((i-1)*m+j,i*m+j+1,0);
                	mmpadd((i-1)*m+j+1,i*m+j,1);
                }
            }
        }
        int maxxx=(n+1)*(m+1);
        for(int i=1;i<=maxxx;i++){
            minn[i]=maxx;
        }
        go();
        if(minn[maxxx]=maxx){
            cout<<minn[maxxx]<<endl;
        }
        else{
            cout<<"NO SOLUTION"<<endl;
        }
    }
    return 0;
}
