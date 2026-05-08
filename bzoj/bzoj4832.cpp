#include<bits/stdc++.h>
#define db double
#define f(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int K,A,B,C;
db f[55][8][8][8],g[55][8][8][8],ans;
int main(){
	int T=read();
	while(T--){
		K=read(),A=read(),B=read(),C=read();
		memset(f,0,sizeof(f));memset(g,0,sizeof(g));
		f[0][A][B][C]=1.0;
		f(k,0,K)f(sum,0,7)f(a,0,sum)f(b,0,sum-a){
			int c=sum-a-b;
			if(!f[k][a][b][c])continue;
			db one=1.0/(1.0+(db)sum);
			f[k+1][a][b][c]+=f[k][a][b][c]*one;
			g[k+1][a][b][c]+=(g[k][a][b][c]+1.0*f[k][a][b][c])*one;
			if(a){
				f[k+1][a-1][b][c]+=f[k][a][b][c]*one*a;
				g[k+1][a-1][b][c]+=g[k][a][b][c]*one*a;
			}
			if(b){
				if(sum==7){
					f[k+1][a+1][b-1][c]+=f[k][a][b][c]*one*b;
					g[k+1][a+1][b-1][c]+=g[k][a][b][c]*one*b;
				}
				else {
					f[k+1][a+1][b-1][c+1]+=f[k][a][b][c]*one*b;
					g[k+1][a+1][b-1][c+1]+=g[k][a][b][c]*one*b;
				}
			}
			if(c){
				if(sum==7){
					f[k+1][a][b+1][c-1]+=f[k][a][b][c]*one*c;
					g[k+1][a][b+1][c-1]+=g[k][a][b][c]*one*c;
				}
				else {
					f[k+1][a][b+1][c]+=f[k][a][b][c]*one*c;
					g[k+1][a][b+1][c]+=g[k][a][b][c]*one*c;
				}
			}
		}
		ans=0.00;
		f(sum,0,7)f(a,0,sum)f(b,0,sum-a){
			int c=sum-a-b;
			ans+=g[K][a][b][c];
		}
		printf("%.2lf\n", ans);
	}
}
