#include<bits/stdc++.h>
#define db double
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n;db fc[105][105];//·½³Ì 
bool guass() {
	rep(j,1,n) {
		int maxn=0;
		rep(i,j+1,n)
			if(fabs(fc[i][j])>fabs(fc[maxn][j]))
				maxn=i;
		if(maxn!=0)swap(fc[maxn],fc[j]);
		if(fc[j][j]==0)
			return printf("No Solution\n"),0;
		rep(i,j+1,n) {
			db div=fc[i][j]/fc[j][j];
			rep(k,j,n+1)
				fc[i][k]-=fc[j][k]*div;
		}
	}
	dep(i,n,1) {
		rep(j,i+1,n)
			fc[i][n+1]-=fc[i][j]*fc[j][n+1];
		fc[i][n+1]/=fc[i][i];
	}
	return 1;
}
int main() {
	n=read();rep(i,1,n) rep(j,1,n+1)
		scanf("%lf",&fc[i][j]);
	if(guass())rep(i,1,n)printf("%.2lf\n",fc[i][n+1]);
	return 0;
}
