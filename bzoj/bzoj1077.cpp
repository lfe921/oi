#include<bits/stdc++.h>
#define rep(i) for(i=0;i<=n+1;i++)
#define _ 55
#define inf 2000
#define Min(a,b) a=min(a,b)
#define Max(a,b) a=max(a,b)
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,A,B,emax[_][_],emin[_][_],c1,c2,c3;
char s[_][_];
void solve(int C,int D){
	if(emin[C][A]>emax[B][D]||emin[D][A]>emax[B][C])c1++;
	if((emin[C][A]==emax[C][A]&&emin[B][D]==emax[B][D]&&emin[C][A]==emin[B][D])||(emin[D][A]==emax[D][A]&&emin[B][C]==emax[B][C]&&emin[D][A]==emin[B][C]))c2++;
	if(emax[C][A]<emin[B][D]||emax[D][A]<emin[B][C])c3++;
}
int main() {
	n=read(),A=read(),B=read();
	for(int i=0;i<=n+1;i++){
		for(int j=0;j<=n+1;j++){
			if(i!=j)emax[i][j]=inf;
		}
	}
	for(int i=1;i<=n;i++)emax[i][0]=emax[n+1][i]=0;
	emax[0][n+1]=2,emax[n+1][0]=-2;
	for(int i=1;i<=n;i++){
		scanf("%s", s[i]+1);
		for(int j=1;j<=n;j++){
			if(s[i][j]=='-')emax[j][i]=-1;
			else if(s[i][j]=='=')emax[i][j]=0;
		}
	}
	for(int k=0;k<=n+1;k++){
		for(int i=0;i<=n+1;i++){
			for(int j=0;j<=n+1;j++){
				Min(emax[i][j],emax[i][k]+emax[k][j]);
			}
		}
	}
	for(int i=0;i<=n+1;i++){
		for(int j=0;j<=n+1;j++){
			if(i!=j)emin[i][j]=-inf;
		}
	}
	for(int i=1;i<=n;i++)emin[0][i]=emin[i][n+1]=0;
	emin[0][n+1]=2,emin[n+1][0]=-2;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(s[i][j]=='-')emin[i][j]=1;
			else if(s[i][j]=='=')emin[i][j]=0;
		}
	}
	for(int k=0;k<=n+1;k++){
		for(int i=0;i<=n+1;i++){
			for(int j=0;j<=n+1;j++){
				Max(emin[i][j],emin[i][k]+emin[k][j]);
			}
		}
	}
	for(int C=1;C<=n;C++)if(C!=A&&C!=B)
		for(int D=1;D<C;D++)if(D!=A&&D!=B)
			solve(C,D);
	printf("%d %d %d\n", c1, c2, c3);
	return 0;
}
/*
6 2 5
?+????
-?+???
?-????
????+?
???-?+
????-?
*/
/*
首先通过差分约束系统建图，用Floyed算法求出任意两个砝码差值的上下界.
然后暴力枚举放在右边的砝码C,D，通过与A,B差值的上下界分类讨论统计方案.
时间复杂度O(N^3).
*/
