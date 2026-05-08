#include<bits/stdc++.h>
#define db double
#define DB __float128
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,K,now,pre=1;
namespace D{
	DB f[2][9001][101][3],ans=0;
	//f[i][j][k][t]表示当前插入到第i个数字,权值和为j,有k段,t表示整个序列两端的情况. 
	//t=0表示这个序列两端都没有放数字，1表示放了一个，2表示放了两个. 
	void print(DB x){
		printf("%d.", (int)x);
		for(;K--;printf("%d", (int)x)){
			x=(x-(int)x)*10;if(!K)x+=0.5;
		}
	}
	void solve(){
		f[0][4500][1][2]=1,f[0][4499][1][1]=2,f[0][4498][1][0]=1;
		for(int i=2;i<=n;i++){
			now^=1,pre^=1,memset(f[now],0,sizeof(f[now]));
			for(int j=0;j<=9000;j++)for(int k=1;k<n;k++){
				if(f[pre][j][k][0]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][0]+=f[pre][j][k][0]*(k+1);
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][0]+=f[pre][j][k][0]*(k-1);
					f[now][j][k][0]+=f[pre][j][k][0]*k*2;
					if(j+i<=9000)f[now][j+i][k][1]+=f[pre][j][k][0]*2;
					if(j>=i)f[now][j-i][k+1][1]+=f[pre][j][k][0]*2;
				}
				if(f[pre][j][k][1]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][1]+=f[pre][j][k][1]*k;
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][1]+=f[pre][j][k][1]*(k-1);
					f[now][j][k][1]+=f[pre][j][k][1]*(k*2-1);
					if(j+i<=9000)f[now][j+i][k][2]+=f[pre][j][k][1];
					if(j>=i)f[now][j-i][k+1][2]+=f[pre][j][k][1]; 
				}
				if(f[pre][j][k][2]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][2]+=f[pre][j][k][2]*(k-1);
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][2]+=f[pre][j][k][2]*(k-1);
					f[now][j][k][2]+=f[pre][j][k][2]*(k*2-2);
				}
			}
		}
		for(int i=4500+m;i<=9000;i++)ans+=f[now][i][1][2];
		for(int i=2;i<=n;i++)ans/=(DB)i;
		print(ans);
	}
}
namespace X{
	db f[2][9001][101][3],ans=0;
	//f[i][j][k][t]表示当前插入到第i个数字,权值和为j,有k段,t表示整个序列两端的情况. 
	//t=0表示这个序列两端都没有放数字，1表示放了一个，2表示放了两个. 
	void print(db x){
		printf("%d.", (int)x);
		for(;K--;printf("%d", (int)x)){
			x=(x-(int)x)*10;if(!K)x+=0.5;
		}
	}
	const int MAX=4500;
	void solve(){
		f[0][4500][1][2]=1,f[0][4499][1][1]=2,f[0][4498][1][0]=1;
		for(int i=2;i<=n;i++){
			now^=1,pre^=1,memset(f[now],0,sizeof(f[now]));
			for(int j=0;j<=9000;j++)for(int k=1;k<n;k++){
				if(f[pre][j][k][0]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][0]+=f[pre][j][k][0]*(k+1);
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][0]+=f[pre][j][k][0]*(k-1);
					f[now][j][k][0]+=f[pre][j][k][0]*k*2;
					if(j+i<=9000)f[now][j+i][k][1]+=f[pre][j][k][0]*2;
					if(j>=i)f[now][j-i][k+1][1]+=f[pre][j][k][0]*2;
				}
				if(f[pre][j][k][1]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][1]+=f[pre][j][k][1]*k;
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][1]+=f[pre][j][k][1]*(k-1);
					f[now][j][k][1]+=f[pre][j][k][1]*(k*2-1);
					if(j+i<=9000)f[now][j+i][k][2]+=f[pre][j][k][1];
					if(j>=i)f[now][j-i][k+1][2]+=f[pre][j][k][1]; 
				}
				if(f[pre][j][k][2]){
					if(j>=(i<<1))f[now][j-(i<<1)][k+1][2]+=f[pre][j][k][2]*(k-1);
					if(j+(i<<1)<=9000)f[now][j+(i<<1)][k-1][2]+=f[pre][j][k][2]*(k-1);
					f[now][j][k][2]+=f[pre][j][k][2]*(k*2-2);
				}
			}
		}
		for(int i=4500+m;i<=9000;i++)ans+=f[now][i][1][2];
		for(int i=2;i<=n;i++)ans/=(db)i;
		print(ans);
	}
}
int main() {
//	freopen("data.in","r",stdin);
	n=read(),m=read(),K=read();
	K<=8?X::solve():D::solve();
	return 0;
}
