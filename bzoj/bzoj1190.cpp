#include<bits/stdc++.h>
using namespace std;
int n,m,a[105][1005],b[105][1005],f[35][1005],p[35],w[35];
int main(){
	while (~scanf("%d%d",&n,&m) &&n!=-1&&m!=-1){
		memset(f,0,sizeof(f)); 
		memset(p,0,sizeof(p)); //p:计数 
		memset(w,0,sizeof(w));
		int l=0; //length 
		for (int i=1; i<=n; i++){
			int x,j=0; 
			scanf("%d",&x);
			while (!(x&1)){j++; x>>=1;}//j：2的几次方 
			a[j][++p[j]]=x; w[j]+=x;//此时的x：原题中的a  
			l=max(l,j); scanf("%d",&b[j][p[j]]);
		}
		for (int i=0; i<=l; i++)
			for (int j=1; j<=p[i]; j++)
				for (int k=w[i]; k>=a[i][j]; k--) 
					f[i][k]=max(f[i][k],f[i][k-a[i][j]]+b[i][j]);
		while (m>>l) l++; l--;
		for (int i=1; i<=l; i++){
			w[i]+=(w[i-1]+1)>>1;
			for (int j=w[i]; j>=0; j--)
				for (int k=0; k<=j; k++)
					f[i][j]=max(f[i][j],f[i][j-k]+f[i-1][min(w[i-1],(k<<1)|((m>>(i-1))&1))]);
		}
		printf("%d\n",f[l][1]);
	}
	return 0;
}
/*错误写法 
int n,m,w[105],v[105],f[1000000];
int main() {
	while(~scanf("%d%d", &n, &m)&&n!=-1&&m!=-1) {
		int minn=999999,ans=0,maxn=0;
		memset(f,0,sizeof(f));
		for(int i=1; i<=n; i++) {
			scanf("%d%d", &w[i], &v[i]);
			maxn+=v[i];
		}
		for(int i=1; i<=n; i++) {
			for(int j=maxn; j>=v[i]; j--) {
				f[j]=min(f[j],f[j-v[i]]-w[i]);
			}
		}
		for(int i=maxn; i>=0; i--)if(f[i]&&f[i]<minn) {
				minn=f[i];
				ans=i;
			}
		printf("%d\n", &ans);
	}
	return 0;
}*/
/*
4 10
8 9
5 8
4 6
2 5
4 13
8 9
5 8
4 6
2 5
16 75594681
393216 5533
2 77
32768 467
29360128 407840
112 68
24576 372
768 60
33554432 466099
16384 318
33554432 466090
2048 111
24576 350
9216 216
12582912 174768
16384 295
1024 76
-1 -1
*/
