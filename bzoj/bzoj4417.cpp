/*
令f[i,j]表示到第2i-1列第j行的方案数，g[i,j]表示到第2i行第j列的方案数。
那么有
f[i,j]=Σg[1..i-1,j]+Σg[1..i-1,j-1]+Σg[1..i-1,j+1]
g[i,j]=Σf[1..i,j]+Σf[1..i,j-1]+Σf[1..i,j+1]
将f[i,j]和g[i,j]重新表示为前缀和形式
f[i,j]=f[i-1,j]+g[i-1,j]+g[i-1,j-1]+g[i-1,j+1]
g[i,j]=g[i-1,j]+f[i,j]+f[i,j-1]+f[i,j+1]
容易想到矩阵乘法
按照这种形式排列
f[i,1], f[i,2], ..., f[i,n], g[i,1], g[i,2], ..., g[i,n]
那么g转移要用到f怎么办？
我们想，让这个矩阵连续乘2个转移矩阵
第一个转移完f和g的前缀和部分。到乘第二个矩阵的时候，f已经转移完了，就能用f的信息了。
真正矩阵乘法把两个转移矩阵乘在一起做就行了。
*/
#include<bits/stdc++.h>
#define mod 30011
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct juzhen{
	int a[155][155],n,m;
    inline void set(int _n, int _m) {
        n = _n, m = _m;
        memset(a, 0, sizeof a);
    }
	juzhen(int N=0,int M=0) {n=N,m=M,memset(a,0,sizeof(a));}
	friend juzhen operator * (juzhen A,juzhen B){
		juzhen ret=juzhen(A.n,B.m);
		for(int i=1;i<=ret.n;i++)for(int j=1;j<=ret.m;j++)
			for(int k=1;k<=A.m;k++)(ret.a[i][j]+=A.a[i][k]*B.a[k][j])%=mod;
		return ret;
	}
	friend juzhen operator ^ (juzhen A,int y){
		juzhen ret=juzhen(A.n,A.m);
		for(int i=1;i<=ret.n;i++)ret.a[i][i]=1;
		for(;y;y>>=1,A=A*A)if(y&1)ret=ret*A;return ret;
	}
}ans1,ans2,zy1,zy2,zy,start;//zy1转移f,zy2转移g.  
int n,m;
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	zy1=juzhen(n<<1,n<<1);
	zy2=juzhen(n<<1,n<<1);
	for(int i=1;i<=n;i++){
		zy1.a[i][i]=zy1.a[i+n][i]=1;
		zy2.a[i][i]=zy2.a[i][i+n]=1;
		if(i!=1)zy1.a[i-1+n][i]=1,zy2.a[i-1][i+n]=1;
		if(i!=n)zy1.a[i+1+n][i]=1,zy2.a[i+1][i+n]=1;
		zy1.a[i+n][i+n]=1,zy2.a[i+n][i+n]=1;
	}
	zy=zy1*zy2;
	start=juzhen(1,n<<1);
	start.a[1][1]=start.a[1][n+1]=1;
	if(n!=1)start.a[1][2+n]=1;
	if((m-1)>>1==0)return printf("%d\n", (m==1)?start.a[1][n]:start.a[1][n<<1]),0;
	ans1=start*(zy^(((m-1)>>1)-1)),ans2=ans1*zy;
	if(m&1)		printf("%d\n", ((ans2.a[1][n]-ans1.a[1][n])%mod+mod)%mod);
	else  printf("%d\n", ((ans2.a[1][n<<1]-ans1.a[1][n<<1])%mod+mod)%mod);
	return 0;
}
