#include<bits/stdc++.h>
#define mod 1000000000
using namespace std;
int m,n,a[15],tmp,f[15][1<<15],l[1<<15],cnt;
int main(){
	scanf("%d%d", &m, &n);
	for(int i=1;i<=m;i++){
		for(int j=1;j<=n;j++){
			scanf("%d", &tmp);
			a[i]=(a[i]<<1)+(1^tmp);
		}
	}
	for(int i=0;i<(1<<n);i++){
		if(!(i&(i<<1)))l[++cnt]=i;
	}
	for(int i=1;i<=cnt;i++){
		if(!(a[1]&l[i]))f[1][l[i]]=1;
	}
	for(int i=2;i<=m;i++){
		for(int j=1;j<=cnt;j++){
			if(!(a[i]&l[j])){
				for(int k=1;k<=cnt;k++){
					if(!(l[k]&a[i-1])){
						if(!(l[k]&l[j]))
							(f[i][l[j]]+=f[i-1][l[k]])%=mod;
					}
				}
			}
		}
	}
	int ans=0;
	for(int i=1;i<=cnt;i++)(ans+=f[m][l[i]])%=mod;
	printf("%d\n", ans);
}
