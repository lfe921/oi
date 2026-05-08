#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#define maxn 100005
using namespace std;
int a[maxn],f[maxn][32],n,m;//32 --> 2的32次方已经很大了，不可能再大了 
void init(){
	for(int i=n;i;i--){
		f[i][0]=a[i];
		for(int j=1;j<=30&&i+(1<<j)-1<=n;j++){
			f[i][j]=max(f[i][j-1],f[i+(1<<(j-1))][j-1]);
		}
	}
}
int query(int l,int r){
	/*int x=0;
	while((1<<(x+1))<r-l+1)x++;*///这种方法有可能是错的 
	int x=log(r-l+1)/log(2);//这一定是对的 
	return max(f[l][x],f[r-(1<<x)+1][x]);
}
int main(){
	scanf("%d%d", &n, &m);
	for(int i=1;i<=n;i++)scanf("%d", &a[i]);
	init();
	for(int i=1;i<=m;i++){
		int l,r;scanf("%d%d", &l, &r);
		printf("%d\n", query(l,r));
	}
	return 0;
}
