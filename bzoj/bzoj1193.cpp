//大范围贪心，然后小范围暴力. 
#include<bits/stdc++.h>
#define aug(x,y) x^=y^=x^=y
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int deltax,deltay,xto,yto,xfr,yfr,ans;
int xx[8]={1,1,-1,-1,2,2,-2,-2},yy[8]={2,-2,2,-2,1,-1,1,-1};
int dis[105][105],qx[10005],qy[10005];
void bfs(){
	memset(dis,-1,sizeof(dis));int head=0,tail=1;
	qx[0]=deltax,qy[0]=deltay,dis[deltax][deltay]=0;
	while(head!=tail){
		int deltax=qx[head],deltay=qy[head];head++;
		for(int k=0;k<8;k++){
			int nowx=deltax+xx[k],nowy=deltay+yy[k];
			if(nowx<0||nowy<0||nowx>100||nowy>100)continue;
			if(dis[nowx][nowy]!=-1)continue;
			dis[nowx][nowy]=dis[deltax][deltay]+1;
			qx[tail]=nowx,qy[tail]=nowy,tail++;
			if(nowx==50&&nowy==50)return;
		}
	}
}
int main(){
	xto=read(),yto=read(),xfr=read(),yfr=read();
	deltax=abs(xto-xfr),deltay=abs(yto-yfr);
	for(;deltax+deltay>=50;ans+=2){
		if(deltax<deltay)aug(deltax,deltay);
		if(deltax-4>=deltay<<1)deltax-=4;
		else deltax-=4,deltay-=2;
	}
	deltax+=50;deltay+=50;bfs();
	printf("%d\n",ans+dis[50][50]);
	return 0;
}
