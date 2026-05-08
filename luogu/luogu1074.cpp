#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int a[10][10];
long long ans=0,maxn=0;
int kuai(int id) {
	if(id<=3)return 1;
	else if(3<id&&id<=6)return 2;
	return 3;
}
int fen(int x,int y) {
	if(x==5&&y==5)return 10;
	else if(x>=4&&x<=6&&y>=4&&y<=6)return 9;
	else if(x>=3&&x<=7&&y>=3&&y<=7)return 8;
	else if(x>=2&&x<=8&&y>=2&&y<=8)return 7;
	else return 6;
}
bool h[10][10],l[10][10],k[4][4][10];//判断i这一 行/列/块 是否用过j数字
bool use[10][10];//有没有确定
void read() {
	for(int i=1; i<=9; i++) {
		for(int j=1; j<=9; j++) {
			scanf("%d", &a[i][j]);
			if(a[i][j]) {
				ans+=a[i][j]*fen(i,j);
				h[i][a[i][j]]=1;
				l[j][a[i][j]]=1;
				k[kuai(i)][kuai(j)][a[i][j]]=1;
				use[i][j]=1;
			}
		}
	}
}
void go(int x,int y) {
	//cout<<x<<" "<<y<<endl;
	//cout<<"ans="<<ans<<endl;
	if(x==0&&y==9) {
		maxn=max(maxn,ans);
		return;
	}
	if(!use[x][y]) {
		int f=fen(x,y),kx=kuai(x),ky=kuai(y);
		int ans1=ans;
		for(int i=9; i>=1; i--) {
			if(!h[x][i]&&!l[y][i]&&!k[kx][ky][i]) {
				h[x][i]=1;
				l[y][i]=1;
				k[kx][ky][i]=1;
				a[x][y]=i;
				ans=ans1+f*i;
				//cout<<x<<" "<<y<<"jakd"<<endl;
				if(y!=1)go(x,y-1);
				else go(x-1,9);
				h[x][i]=0;
				l[y][i]=0;
				k[kx][ky][i]=0;
				a[x][y]=0;
				//ans-=f*i;
			}
		}
	} else {
		if(y==1)go(x-1,9);
		else go(x,y-1);
	}
}
void write() {
	if(maxn==0)printf("-1\n");
	else printf("%lld\n", maxn);
}
int main() {
	read();
	go(9,9);
	write();
	return 0;
}
