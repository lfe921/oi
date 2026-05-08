#include<cstdio>
#include<algorithm>
#include<map>
#include<queue>
using namespace std;
typedef unsigned long long ull;
int c[37]={0,0,0,0,0,0,0,
			 1,1,0,0,0,0,
			 2,2,2,0,0,0,
			 3,3,3,3,0,0,
			 4,4,4,4,4,0,
			 5,5,5,5,5,5};
const int fx[4]={-1,-1,1,1},fy[4]={-1,0,0,1};
int t,a[40],dx,dy;
ull d[37];
map<ull,int> m[2];
struct heapnode{
	int p[37];
	ull hash;
	int x,y,flag,step;
	void gethash() {
		hash=0;
		for(int i=1;i<=36;i++) hash+=d[i]*(ull)p[i];
	}
};
int bfs() {
	ull _hash;queue<heapnode> Q;heapnode hn1,hn2;
	for(int i=1;i<=36;i++) hn1.p[i]=a[i],hn2.p[i]=c[i];
	hn1.gethash();hn2.gethash();
	hn1.x=dx,hn1.y=dy,hn1.step=0,hn1.flag=0;
	hn2.x=1,hn2.y=1,hn2.step=0,hn2.flag=1;
	m[0][hn1.hash]=0,m[1][hn2.hash]=0;
	Q.push(hn1);Q.push(hn2);
	while(!Q.empty()) {
		heapnode hn=Q.front();Q.pop();
		if(hn.step>10) continue;
		if(m[hn.flag^1].count(hn.hash)) return m[hn.flag^1][hn.hash]+hn.step;
		for(int i=0;i<4;i++) {
			heapnode thn=hn;
			int p=fx[i]+thn.x,q=fy[i]+thn.y;
			if(p>=1&&p<=6&&q>=1&&q<=6&&q<=p) {
				swap(thn.p[(p-1)*6+q],thn.p[(thn.x-1)*6+thn.y]);
				thn.gethash();
				if(m[thn.flag].count(thn.hash)) continue;
				thn.x=p,thn.y=q;
				thn.step++;
				m[thn.flag][thn.hash]=thn.step;
				Q.push(thn);
			}
		}
	}
	return -1;
}
int main() {
	scanf("%d",&t);
	d[0]=1;
	for(int i=1;i<=36;i++) d[i]=d[i-1]*7;
	while(t--) {
		m[0].clear();m[1].clear();
		for(int i=1;i<=6;i++) {
			for(int j=1;j<=i;j++) {
				int tmp=(i-1)*6+j;
				scanf("%d",&a[tmp]);
				if(a[tmp]==0) dx=i,dy=j;
			}
		}
		int tmp=bfs();
		if(tmp==-1) printf("too difficult\n");
		else printf("%d\n",tmp);
	}
	return 0;
}
