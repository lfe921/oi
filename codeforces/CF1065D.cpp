#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct MP{
	int x,y;
	MP(int X=0,int Y=0):x(X),y(Y) {}
	inline bool operator < (const MP &B) const {return x==B.x?y<B.y:x<B.x;}
	inline MP operator + (const MP &B) const {return MP(x+B.x,y+B.y);}
};
int n,N,cnt,a[12][12],px[105],py[105];
MP d[305][305],ans,ret[3],tmp[3];
#define po(i,j) ((i-1)*n+j)
int dx[8]={2,-2,2,-2,1,-1,1,-1};
int dy[8]={1,1,-1,-1,2,2,-2,-2};
void ck(int id,int x,int y,int d1,int d2){
	int X=x+d1,Y=y+d2;if(X>0&&X<=n&&Y>0&&Y<=n)d[id][po(X,Y)+N]=MP(1,0);
}
void upd_dis(int id,int x,int y,int dis,int X,int Y){
	X=x+dis,Y=y+dis;if(X>0&&X<=n&&Y>0&&Y<=n)d[id][po(X,Y)+(N<<1)]=MP(1,0);
	X=x+dis,Y=y-dis;if(X>0&&X<=n&&Y>0&&Y<=n)d[id][po(X,Y)+(N<<1)]=MP(1,0);
	X=x-dis,Y=y+dis;if(X>0&&X<=n&&Y>0&&Y<=n)d[id][po(X,Y)+(N<<1)]=MP(1,0);
	X=x-dis,Y=y-dis;if(X>0&&X<=n&&Y>0&&Y<=n)d[id][po(X,Y)+(N<<1)]=MP(1,0);
}
int lst[3],now[3];
int main(){
	n=read(),N=n*n,cnt=N+(N<<1);
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
		a[i][j]=read(),px[a[i][j]]=i,py[a[i][j]]=j;
	for(int i=0;i<=cnt;i++)
		for(int j=0;j<=cnt;j++)d[i][j]=MP(0x3f3f3f3f,0);
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
		int id1=po(i,j),id2=id1+N,id3=id2+N;
		for(int p=1;p<=n;p++)
			d[id1][po(i,p)]=d[id1][po(p,j)]=MP(1,0);
		for(int p=0;p<8;p++)ck(id2,i,j,dx[p],dy[p]);
		for(int p=1;p<=n;p++)upd_dis(id3,i,j,p,0,0);
		d[id1][id1]=d[id2][id2]=d[id3][id3]=MP(0,0);
		d[id1][id2]=d[id1][id3]=d[id2][id3]=MP(1,1);
		d[id2][id1]=d[id3][id1]=d[id3][id2]=MP(1,1);
	}
	int Po=po(px[1],py[1]);d[0][0]=MP(0,0);
	d[0][Po]=d[0][Po+N]=d[0][Po+(N<<1)]=MP(0,0);
	for(int k=0;k<=cnt;k++)
		for(int i=0;i<=cnt;i++)for(int j=0;j<=cnt;j++)
			if(d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
	for(int i=1;i<=N;lst[0]=now[0],lst[1]=now[1],lst[2]=now[2],i++){
		now[0]=po(px[i],py[i]),now[1]=now[0]+N,now[2]=now[1]+N;
		for(int j=0;j<3;j++)tmp[j]=ret[j],ret[j]=ret[j]+d[lst[j]][now[j]];
		for(int p=0;p<3;p++)for(int q=0;q<3;q++)
			ret[p]=min(ret[p],tmp[q]+d[lst[q]][now[p]]);
	}
	ans=min(ret[0],min(ret[1],ret[2]));
	printf("%d %d\n", ans.x, ans.y);
	return 0;
}
