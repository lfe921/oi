#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
/*inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())(fu|=(ch=='-'));
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}*/
inline char nc() {
    static char buf[100000], *p1 = buf, *p2 = buf;
    return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++;
}

inline int re() {
    char ch = nc();
    register int sum = 0;
    while (!(ch >= '0' && ch <= '9')) ch = nc();
    while (ch >= '0' && ch <= '9') sum = sum * 10 + ch - 48, ch = nc();
    return sum;
}
#define read() re()
int l,r;
ll add(ll x){return x>=mod?x-mod:x;}
//f[i][j][k]:到第i个,前一个j,前两个k -> 矩乘.
struct juzhen {
	ll a[17][17];
	juzhen() {memset(a,0,sizeof(a));}
	juzhen operator * (const juzhen &b) const {
		juzhen ret;
		for(int i=0; i<=16; i++)for(int j=0; j<=16; j++)
			for(int k=0; k<=16; k++)ret.a[i][j]=(ret.a[i][j]+a[i][k]*b.a[k][j])%mod;
		return ret;
	}
};
int calc(int n) {
	if(n==0)return 0;if(n==1)return 4;if(n==2)return 8;
	juzhen A=juzhen(),B=juzhen(),zy=juzhen();
	for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(i!=j&&i+j!=3){//0-白  1-红  2-黑  3-黄. 
		for(int k=0;k<4;k++)if(j!=k&&j+k!=3&&!(i==2&&j==0&&k==1)&&!(i==1&&j==0&&k==2))
			zy.a[i*4+j][j*4+k]=1,zy.a[i*4+j][16]++;
		A.a[0][i*4+j]=B.a[0][i*4+j]=1;
	}
	A.a[0][16]=B.a[0][16]=8,zy.a[16][16]=1;
	int n1=n-2,n2=(n+1)/2-2;
	for(;n1||n2;n1>>=1,n2>>=1,zy=zy*zy){
		if(n1&1)A=A*zy;if(n2&1)B=B*zy;
	}
	return (add(A.a[0][16]+B.a[0][16])*500000004LL+4)%mod;
}
int main() {
	l=read(),r=read(),printf("%d\n", (int)add(calc(r)-calc(l-1)+mod));
	return 0;
}
