#include <bits/stdc++.h>
#define ui unsigned int
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,p,K,a[4][7],able[71];
ui ans;
struct juzhen {
	ui w[71][71];
	void init() {
		memset(w,0,sizeof(w));
		for(int i=0; i<1<<m; i++)w[i][i]=1;
	}
} mat,tmp;
int poss(int x,int y) {
	if(K+y<0||K+y>=p)return 0;
	return a[1+x][K+y];
}
void mul(juzhen &r1,juzhen &r2,juzhen &r3) {
	memset(&tmp,0,sizeof(tmp));
	for(int k=0; k<1<<m; k++)
		for(int i=0; i<1<<m; i++)if(r2.w[i][k])
				for(int j=0; j<1<<m; j++)if(r3.w[k][j])
						tmp.w[i][j]=tmp.w[i][j]+r2.w[i][k]*r3.w[k][j];
	memcpy(r1.w,tmp.w,sizeof(r1.w));
}
juzhen qpow(juzhen x,int y) {
	juzhen ret;
	ret.init();
	while(y) {
		if(y&1)mul(ret,ret,x);
		mul(x,x,x);
		y>>=1;
	}
	return ret;
}
int main() {
	n=read(),m=read(),p=read(),K=read();
	for(int i=0; i<3; i++)
		for(int j=0; j<p; j++)a[i][j]=read();
	for(int i=0; i<1<<m; i++) {
		able[i]=1;
		for(int j=0; j<m; j++)if(i>>j&1){
			for(int k=0; k<m; k++)if((i>>k&1)&&k!=j){
				if(poss(0,k-j))able[i]=0;
			}
		}
	}
	for(int i=0; i<1<<m; i++)if(able[i]){
		for(int j=0; j<1<<m; j++)if(able[j]) {
			mat.w[i][j]=1;
			for(int k=0; k<m; k++)if(i>>k&1)
				for(int u=0; u<m; u++)if(j>>u&1)
					if(poss(1,u-k)||poss(-1,k-u))mat.w[i][j]=0;
		}
	}
	mat=qpow(mat,n);
	for(int i=0; i<1<<m; i++)
		ans+=mat.w[0][i];
	printf("%u\n", ans);
	return 0;
}
