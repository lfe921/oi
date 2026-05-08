//矩阵快速幂优化数位dp 
#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add(long long &x,long long y){x+=y;x=x<mod?x:x-mod;}
int n,k,m,one[128],S;
char _[55];
struct Matrix{
	long long a[128][128];
	Matrix() {memset(a,0,sizeof(a));}
	inline Matrix operator * (const Matrix &B) const {
		Matrix ret;for(int k=0;k<S;k++)
			for(int i=0;i<S;i++)if(a[i][k])for(int j=0;j<S;j++)
				add(ret.a[i][j],a[i][k]*B.a[k][j]%mod);return ret;
	}
	friend Matrix operator ^ (Matrix A,int y) {
		Matrix ret;for(int i=0;i<S;i++)ret.a[i][i]=1;
		for(;y;y>>=1,A=A*A)if(y&1)ret=ret*A;return ret;
	}
}mat,modify;
int main() {
	n=read(),k=read(),S=1<<n;
	scanf("%s", _+1),m=strlen(_+1);
	for(int i=0;i<S;i++)
		one[i]=one[i>>1]^(i&1),mat.a[i][i]=1;
	for(int i=1;i<=m;mat=mat*modify,i++){
		memset(modify.a,0,sizeof(modify.a));
		for(int pre=0,p,s;pre<S;pre++)
			for(int to=0;to<S;to++)if(!one[to]){//异或和为0 
				for(p=1,s=pre;p<=n;p++)if(!(pre&(1<<(p-1)))){
					int l=(to>>(p-1))&1,r=p==n?_[i]-'0':(to>>p)&1;
					if(l>r)goto no;s|=(l<r)<<(p-1);
				}
				modify.a[pre][s]++;no:;
			}
	}
	printf("%lld\n", (mat^k).a[0][S-1]);
	return 0;
}
