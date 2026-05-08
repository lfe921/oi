#include<bits/stdc++.h>
#define M 1010
using namespace std;
struct abcd {
	int to,next;
} table[M<<1];
int head[M],tot,n,m;
int result[M],state[M],T;
void Add(int x,int y) {
	table[++tot].to=y;
	table[tot].next=head[x];
	head[x]=tot;
}
bool Hungary(int x) {
	int i;
	for(i=head[x]; i; i=table[i].next) {
		if(state[table[i].to]==T)continue;
		state[table[i].to]=T;
		if( !result[table[i].to]||Hungary(result[table[i].to]) ) {
			result[table[i].to]=x;
			return true;
		}
	}
	return false;
}
int main() {
	int i,x,y;scanf("%d%d", &n, &m);
	for(i=1; i<=m; i++) {
		scanf("%d%d",&x,&y);
		++x,++y,Add(i,x),Add(i,y),++T;
		if(!Hungary(i))return printf("%d\n", i-1),0;
	}
	return printf("%d\n", m),0;
}
