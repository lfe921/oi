#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,num,K,N,sum[100005],c[100005][15],ans;
struct point{
	int x,y;
	int lft,rit,up,dn;
	inline bool operator < (const point &B) const {return y==B.y?x<B.x:y<B.y;}
}a[100005];
#define X a[i].x
#define U a[i].up
#define D a[i].dn
bool cmp(const point &A,const point &B){return A.x<B.x;}
void init(){
	n=read(),m=read(),num=read();
	for(int i=1;i<=num;i++)
		X=read(),a[i].y=read();
	sort(a+1,a+1+num,cmp),a[1].up=1;
	for(int i=2;i<=num;i++)
		U=a[i-1].up+(X!=a[i-1].x);
	for(int i=1;i<=num;i++)X=U,U=0;
	N=a[num].x;sort(a+1,a+1+num);
	for(int i=1,cnt=0;i<=num;i++){
		cnt=a[i].y==a[i-1].y?cnt+1:1;
		a[i].lft=cnt,U=++sum[X];
	}
	for(int i=1;i<=N;i++)sum[i]=0;
	for(int i=num,cnt=0;i>=1;i--){
		cnt=a[i].y==a[i+1].y?cnt+1:1;
		a[i].rit=cnt,D=sum[X]++;
	}
}
struct bit{
	int c[100005],R;
	void add(int x,int v){for(;x<=N;x+=(x&-x))c[x]+=v;}
	int ask(int x){for(R=0;x;x-=(x&-x))R+=c[x];return R;}
}t;
int main(){
	init();c[0][0]=1;K=read();
	for(int i=1,j,up;i<=num;i++)
		for(c[i][0]=j=1,up=K>i?i:K;j<=up;j++)
			c[i][j]=c[i-1][j-1]+c[i-1][j];
	t.add(a[1].x,c[a[1].up][K]*c[a[1].dn][K]);
	for(int i=2;i<=num;i++){
		t.add(X,c[U][K]*c[D][K]-t.ask(X)+t.ask(X-1));
		if(a[i].y==a[i-1].y)
			ans+=c[a[i-1].lft][K]*c[a[i].rit][K]*(t.ask(X-1)-t.ask(a[i-1].x));
	}
	printf("%d\n", ans&2147483647);
	return 0;
}
