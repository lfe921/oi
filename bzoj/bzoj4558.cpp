#include<bits/stdc++.h>
#define mod 100000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k;long long ans;
struct HASH{
	int head[10007],eot;
	struct edge{
		int tx,ty,nxt;
	}e[10007];
	int val(int x,int y){
		return (int)((1LL*x*19260817%10007+1LL*y*19890604%10007)%10007);
	}
	void insert(int x,int y){
		int f=val(x,y);e[++eot]=(edge){x,y,head[f]},head[f]=eot;
	}
	int find(int x,int y){
		int f=val(x,y);for(int i=head[f];i;i=e[i].nxt)
			if(e[i].tx==x&&e[i].ty==y)return 1;return 0;
	}
}mp;
struct point{
	int x,y;
	void Read(){x=read(),y=read(),mp.insert(x,y);}
}p[2005];
long long num1,num2,num3,num4;
void add(int x1,int x2,int y){
	if(!x1||!x2||y<2)return;y=min(y,x1+x2),x1=min(x1,y-1),x2=min(x2,y-1);
	num1=(num1+1LL*(y-x1)*x1%mod+1LL*(y-x2+x1-1)*(x1+x2-y)/2LL%mod)%mod;
}
void Add(int x1,int y1,int x2,int y2){
	if(0<=x1&&x1<=n&&0<=x2&&x2<=n&&0<=y1&&y1<=m&&0<=y2&&y2<=m){
		num2++;if(!mp.find(x1,y1))num3+=mp.find(x2,y2);
		else (mp.find(x2,y2)?num3+=2,num4++:num3++);
	}
}
void calc(int x1,int y1,int x2,int y2){
	int dx=x2-x1,dy=y2-y1;
	Add(x1+dy,y1-dx,x2+dy,y2-dx);
	Add(x1-dy,y1+dx,x2-dy,y2+dx);
	if(abs(dx+dy)&1)return;
	dy=(dx+dy)>>1,dx-=dy;
	Add(x1+dx,y1+dy,x2-dx,y2-dy);
}
int main(){
	n=read(),m=read(),k=read();
	for(int i=1;i<=k;i++)p[i].Read();
	for(int i=1,up=min(n,m);i<=up;i++)
		ans=(ans+1LL*(n-i+1)*(m-i+1)%mod*i%mod)%mod;
	for(int i=1;i<=k;i++){
		num1=(num1+min(p[i].x,p[i].y)+min(p[i].x,m-p[i].y))%mod;
		num1=(num1+min(n-p[i].x,p[i].y)+min(n-p[i].x,m-p[i].y))%mod;
		add(p[i].x,n-p[i].x,p[i].y),add(p[i].x,n-p[i].x,m-p[i].y);
		add(p[i].y,m-p[i].y,p[i].x),add(p[i].y,m-p[i].y,n-p[i].x);
	}
	for(int i=1;i<k;i++)for(int j=i+1;j<=k;j++)
		calc(p[i].x,p[i].y,p[j].x,p[j].y);
//	cout<<ans<<" "<<num1<<" "<<num2<<" "<<num3<<" "<<num4<<endl;
	printf("%lld\n", (ans-num1+num2-num3/3+num4/6+mod)%mod);
	return 0;
}
