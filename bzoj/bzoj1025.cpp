#include<bits/stdc++.h>
#define _ 1005
#define ll long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,prime[_],pcnt;bool is_prime[_];
void init(){
	for(int i=2;i<=1000;i++){
		if(!is_prime[i])prime[++pcnt]=i;
		for(int j=1;j<=pcnt&&i*prime[j]<=1000;j++){
			is_prime[i*prime[j]]=1;if(i%prime[j]==0)break;
		}
	}
}
/*
这道题可以转换一下. 
试想每一个对应关系a-b为从a->b的一条边, 
那么图中一定存在n条边且每个点入度出度都为1, 
易证一定存在一个或几个环. 
实际上排数就是这几个环大小的最小公倍数.  
即求和为n的数列的最小公倍数种数.  
*/
ll f[_][_],ans;
//f[i][j] means that when we visit i-th prime, and the num of has been used is j
int main() {
	n=read();init();
	f[0][0]=1;
	for(int i=1;i<=pcnt;i++){
		for(int j=0;j<=n;j++)f[i][j]=f[i-1][j];
		for(int j=prime[i];j<=n;j*=prime[i])
			for(int k=0;k<=n-j;k++)f[i][k+j]+=f[i-1][k];
	}
	for(int i=0;i<=n;i++)ans+=f[pcnt][i];
	//why we add f[tot][i] when i<n ? 
	//because that means we has (n-i) self ring. 
	printf("%lld\n", ans);
	return 0;
}
