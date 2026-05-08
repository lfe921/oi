#include<bits/stdc++.h>
#define mod 1024
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct juzhen{
	int a[2][2];
	juzhen() {memset(a,0,sizeof(a));}
	juzhen operator * (juzhen jz) {
		juzhen ret;
		for(int i=0;i<2;i++)
			for(int j=0;j<2;j++){
				ret.a[i][j]=0;
				for(int k=0;k<2;k++)
					(ret.a[i][j]+=a[i][k]*jz.a[k][j])%=mod;
			}
		return ret;
	}
}A,B;
juzhen Q_P(juzhen A,int y){
	juzhen ret;
	for(int i=0;i<2;i++)
		ret.a[i][i]=1;
	for(;y;y>>=1,A=A*A)
		if(y&1)ret=ret*A;
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	A.a[0][0]=5,A.a[0][1]=12;
	A.a[1][0]=2,A.a[1][1]=5;
	for(int T=read(),n,ans;T--;){
		n=read();B=Q_P(A,n-1);
	//	for(int i=0;i<2;i++)for(int j=0;j<2;j++)cout<<B.a[i][j]<<" ";cout<<endl;
		ans=B.a[0][0]*5+B.a[0][1]*2;
		printf("%d\n", (ans*2-1)%mod);
	}
	return 0;
}
