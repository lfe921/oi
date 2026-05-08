#include<bits/stdc++.h>
#define foor(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
using namespace std;
int T,n,m,qk[20][20],f[1<<20];//qk:情况 f:dp
double x[20],y[20];
void init() {
	foor(i,1,n)foor(j,i+1,n) {//压行大法好
		//f(x)=Ax^2+Bx
		//A=a/f  B=b/f
		double a=x[j]*y[i]-x[i]*y[j];
		double b=x[i]*x[i]*y[j]-x[j]*x[j]*y[i];
		double f=x[i]*x[j]*(x[i]-x[j]);
		qk[i][j]=0;//比memset快
		if (a*f<0)  for(int k=1; k<=n; k++)
				if (fabs(a*x[k]*x[k]+b*x[k]-f*y[k])<0.0000001)
					qk[i][j]|=1<<(k-1);//找出所有被这条抛物线经过的交点
		//qk[i][j]:经过点i，点j的抛物线
	}
}
main() {
	scanf("%d",&T);
	while (T--) {
		scanf("%d%d",&n,&m);
		foor(i,1,n)scanf("%lf%lf",&x[i],&y[i]);
		init();
		//dp开始
		memset(f,0x3f,sizeof(f));  f[0]=0;
		for(int k=0; k<=(1<<n)-1; k++) {
			int i=1;while ((k>>(i-1))&1)i++;//找出最靠右的0,以防止有些情况没有被枚举到
			f[(1<<(i-1))|k]=f[k]+1<f[(1<<(i-1))|k]?f[k]+1:f[(1<<(i-1))|k];
			for(int j=i+1; j<=n; j++)
				f[k|qk[i][j]]=f[k]+1<f[k|qk[i][j]]?f[k]+1:f[k|qk[i][j]];//状态转移方程
		}
		printf("%d\n",f[(1<<n)-1]);//输出都有猪的情况
	}
}
