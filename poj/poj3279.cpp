#include<cstdio>
#include<cstring>
int n,m,map[20][20];
int final[20][20];//保存最优解
int tmp[20][20];//保存中间结果
int pos[5][2]= {{1,0},{-1,0},{0,0},{0,-1},{0,1}};
int check(int x,int y) { //查询（x,y）的颜色
	int i,c=map[x][y];
	for(i=0; i<5; ++i) {
		int x2=x+pos[i][0],y2=y+pos[i][1];
		if(0<=x2&&x2<n&&0<=y2&&y2<m)
			c+=tmp[x2][y2];
	}
	return c%2;
}
int ffdg() {
	int i,j,res;
	for(i=1; i<n; ++i) {
		for(j=0; j<m; ++j) {
			if(check(i-1,j)!=0)//上方格子是黑色，必须必须反转（i,j）号格子
				tmp[i][j]=1;
		}
	}
	for(i=0; i<m; ++i) { //判断最后一行是否全白
		if(check(n-1,i)!=0)//当前方案不行
			return -1;
	}
	res=0;
	for(i=0; i<n; ++i) {
		for(j=0; j<m; ++j) {
			res+=tmp[i][j];//统计当前方案的反转次数
		}
	}
	return res;
}
int main() {
	int i,j,ans,num;
	while(scanf("%d%d",&n,&m)!=EOF) {
		for(i=0; i<n; ++i) {
			for(j=0; j<m; ++j)
				scanf("%d",&map[i][j]);
		}
		ans=-1;
		//按照字典序尝试第一行所有的可能性，方案为2^m种
		for(i=0; i< 1<<m; ++i) {
			memset(tmp,0,sizeof(tmp));
			for(j=0; j<m; ++j)
				tmp[0][m-j-1]=i>>j&1;
			num=ffdg();
			if(num>=0&&(ans<0||ans>num)) {
				ans=num;
				memcpy(final,tmp,sizeof(tmp));//把tmp数组复制给final数组
			}
		}
		if(ans==-1)
			printf("IMPOSSIBLE\n");
		else {
			for(i=0; i<n; ++i) {
				for(j=0; j<m; ++j) {
					printf("%d ",final[i][j]);
				}
				printf("\n");
			}
		}
	}
	return 0;
}
/*#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int n,m,a[20][20],ans=-1,tmp[20][20],final[20][20];
int pos[5][2]= {{1,0},{-1,0},{0,0},{0,-1},{0,1}};
int check(int x,int y) { //巧妙地找颜色
	int tmpp=a[x][y];
	for(int i=0; i<=4; i++) {
		int xx=x+pos[i][0],yy=y+pos[i][1];
		if(xx>=1&&xx<=n&&yy>=1&&yy<=m)tmpp+=tmp[xx][yy];
	}
	return tmpp%2;
}
int ffdg() {
	for(int i=2; i<=n; i++) {
		for(int j=1; j<=m; j++) {
			if(check(i-1,j)!=0)tmp[i][j]=1;
		}
	}
	//下面判断最后一行，得出结果
	for(int i=1; i<=m; i++)if(check(n,i))return -1;
	int ret=0;
	for(int i=1; i<=n; i++)for(int j=1; j<=m; j++)ret+=tmp[i][j];
	return ret;
}
int main() {
	while(scanf("%d%d", &n, &m)!=EOF) {
		for(int i=1; i<=n; i++) {
			for(int j=1; j<=m; j++) {
				scanf("%d", &a[i][j]);
			}
		}
		ans=-1;
		int mm=(1<<m);
		for(int i=0; i<mm; i++) { //枚举第一行取反
			memset(tmp,0,sizeof(tmp));
			for(int j=1; j<=m; j++) {
				//if((i>>(m-j-1)))
				//tmp[1][j]=i>>(m-j-1)&1;
				tmp[1][m-j-1]=i>>j&1;
			}
			int num=ffdg();
			if(num>=0&&(ans<0||ans>num)) {
				ans=num;
				memcpy(final,tmp,sizeof(tmp));
			}
		}
		if(ans==-1)printf("IMPOSSIBLE\n");
		else {
			for(int i=1; i<=n; i++) {
				for(int j=1; j<=m; j++) {
					printf("%d", final[i][j]);
				}
				printf("\n");
			}
		}
	}
	return 0;
}*/
