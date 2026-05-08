#include<cstdio>
#include<iostream>
using namespace std;
#include<cassert>
#include<algorithm>
#include<cstdlib>
#include<cstring>
#include<cmath>
const int N=3e4+5,M=3e4+5;
int n;

char * cp=(char *)malloc(2000000);
void in(int &x) {
	bool flag=0;
	while(*cp<'0'||*cp>'9')flag=*cp++=='-';
	for(x=0; *cp>='0'&&*cp<='9';)x=x*10+(*cp++^'0');
	if(flag)x=-x;
}

int ptr[N],next[N<<1],succ[N<<1],etot=1;
void addedge(int from,int to) {
	next[etot]=ptr[from],ptr[from]=etot,succ[etot++]=to;
}

const int B=650;
//块的个数是2N/B，块的大小是2B。
struct PS {
	int bpos,pos;
} pos[N<<1];
int block[2000+5][2000+5];
struct SS {
	int num,w;
	bool operator < (const SS &o)const {
		return w<o.w;
	}
} sorted[2000+5][2000+5];
int w[N<<1],ptot;
int bnext[2000+5],btot=1;
int cur[N],fa[N];
int depth[N<<1],mindep[2000+5];
void out() {
	for(int i=1; i<btot; ++i) {
		printf("------%d-----\n",i);

		printf("sorted by dfn:");
		for(int j=1; j<=block[i][0]; ++j)printf("%d ",block[i][j]);
		puts("");

		printf("sorted by w:");
		for(int j=1; j<=block[i][0]; ++j)printf("{%d,%d} ",sorted[i][j].num,sorted[i][j].w);
		puts("");

		printf("mindep=%d\n",mindep[i]);

		printf("bnext=%d\n",bnext[i]);
	}

	printf("pos:\n");
	for(int i=1; i<ptot; ++i)printf("pos[%d]={%d,%d}\n",i,pos[i].bpos,pos[i].pos);
}
void build() {
	for(int i=n; i; --i)cur[i]=ptr[i];
	memset(mindep,127,sizeof(mindep));
	for(int node=1; node;) {
		if(cur[node]==ptr[node]) {
			depth[node]=depth[fa[node]]+1;

			if(block[btot][0]==B)++btot;
			block[btot][++block[btot][0]]=node;
			sorted[btot][block[btot][0]]=(SS) {
				node,w[node]
			};
			pos[node]=(PS) {
				btot,block[btot][0]
			};
			mindep[btot]=min(mindep[btot],depth[node]);
		}
		if(cur[node])
			if(succ[cur[node]]==fa[node])cur[node]=next[cur[node]];
			else {
				fa[succ[cur[node]]]=node;
				node=succ[cur[node]];
				cur[fa[node]]=next[cur[fa[node]]];
			}
		else node=fa[node];
	}
	++btot;
	for(int i=btot-2; i; --i)bnext[i]=i+1;
	for(int i=1; i<btot; ++i)sort(sorted[i]+1,sorted[i]+block[i][0]+1);

	//out();
}
void update(int u) {
	int i=pos[u].bpos,j=block[i][0];
	while(sorted[i][j].num!=u)--j;
	for(; j<block[i][0]; ++j)sorted[i][j]=sorted[i][j+1];
	int x=lower_bound(sorted[i]+1,sorted[i]+block[i][0],(SS) {0,w[u]})-sorted[i];
	for(j=block[i][0]; j>x; --j)sorted[i][j]=sorted[i][j-1];
	sorted[i][x]=(SS) {u,w[u]};
}
int main() {
//	freopen("bzoj_3720.in","r",stdin);
//	freopen("bzoj_3720.out","w",stdout);
	fread(cp,1,2000000,stdin);
	in(n);
	int u,v;
	for(int i=n; --i;) {
		in(u),in(v);
		addedge(u,v),addedge(v,u);
	}
	for(int i=1; i<=n; ++i)in(w[i]);
	ptot=n+1;
	build();
	int m;
	in(m);
	int op,x;
	int lastans=0;
	int i,j,tmp;
	while(m--) {
		in(op),in(u),in(x);
		u^=lastans,x^=lastans;
		//printf("----%d,%d,%d------\n",op,u,x);
		switch(op) {
			case 0:
				lastans=0;
				lastans+=w[u]>x;
				for(i=pos[u].bpos,j=pos[u].pos+1; j<=block[i][0]&&depth[block[i][j]]>depth[u]; ++j) {
					lastans+=w[block[i][j]]>x;
					//printf("%d w[%d] %d\n",block[i][j],w[block[i][j]],x);
				}
				if(j>block[i][0]) {
					for(i=bnext[pos[u].bpos]; i&&mindep[i]>depth[u]; i=bnext[i]) {
						lastans+=block[i][0]-(upper_bound(sorted[i]+1,sorted[i]+block[i][0]+1,(SS) {
							0,x
						})-sorted[i])+1;
						//printf("%d\n",(upper_bound(sorted[i]+1,sorted[i]+block[i][0]+1,(SS){0,x})-sorted[i]));
					}
					for(j=1; i&&depth[block[i][j]]>depth[u]; ++j)lastans+=w[block[i][j]]>x;
				}
				printf("%d\n",lastans);
				break;
			case 1:
				w[u]=x;
				update(u);
				break;
			case 2:
				depth[ptot]=depth[u]+1;
				w[ptot]=x;
				x=pos[u].pos;
				for(i=pos[u].bpos,j=++block[i][0]-1; j>x; --j) {
					block[i][j+1]=block[i][j];
					++pos[block[i][j]].pos;
				}
				block[i][j+1]=ptot;
				pos[ptot]=(PS) {pos[u].bpos,x+1};
				sorted[i][block[i][0]]=(SS) {ptot,w[ptot]};
				update(ptot);
				if(block[i][0]==B<<1) {
					bnext[btot]=bnext[i];
					bnext[i]=btot;
					i=pos[u].bpos;
					block[i][0]=0;
					memcpy(block[btot]+1,block[i]+B+1,sizeof(int)*B);
					for(j=B; j; --j)pos[block[btot][j]]=(PS) {
						btot,j
					};
					for(j=1; j<=B<<1; ++j) {
						tmp=pos[sorted[i][j].num].bpos;
						//cout<<sorted[i][j].num<<"->"<<tmp<<endl;
						sorted[tmp][++block[tmp][0]]=sorted[i][j];
					}
					mindep[i]=depth[block[i][1]];
					for(j=B; j>1; --j)mindep[i]=min(mindep[i],depth[block[i][j]]);
					mindep[btot]=depth[block[btot][1]];
					for(j=B; j>1; --j)mindep[btot]=min(mindep[btot],depth[block[btot][j]]);
					++btot;
				}
				++ptot;
				break;
		}
	}
}
