#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace fushu{
	#define db double
	#define comp Complex
    struct Complex{
        db a,b;//Êµ²¿,Ðé²¿. 
        comp(db A=0,db B=0) {a=A,b=B;}
        comp operator + (const comp &B) const {return comp(a+B.a,b+B.b);}
        comp operator - (const comp &B) const {return comp(a-B.a,b-B.b);}
        comp operator * (const comp &B) const {return comp(a*B.a-b*B.b,a*B.b+b*B.a);}
        comp operator / (const db &B) const {return comp(a/B,b/B);}
    };
}
using namespace fushu;
namespace FFT{
    int N=1,rev[1960005];
    const db pi=acos(-1);
    void dft(comp *a,int flag){
        for(int i=0;i<N;i++)
            if(i<rev[i])swap(a[i],a[rev[i]]);
        for(int len=2,mid;len<=N;len<<=1){
            mid=len>>1;
            comp spin=comp(cos(2*pi/len),flag*sin(2*pi/len));
            for(int j=0;j<N;j+=len){
                comp now=comp(1,0),tmp;
                for(int k=j;k<j+mid;k++){
                    tmp=now*a[k+mid];
                    a[k+mid]=a[k]-tmp;
                    a[k]=a[k]+tmp;
                    now=now*spin;
                }
            }
        }
        if(flag==-1)for(int i=0;i<N;i++)a[i].a/=N;
    }
}
using namespace FFT;
int n,m,nm,X1=800,Y1=800,X2,Y2,ans;
char mp[705][705];bool vis[705][705];
comp a[1960005],b[1960005];
queue<pair<int,int> > q;
#define fi first
#define se second
int dx[4]={1,-1,0,0};
int dy[4]={0,0,1,-1};
void bfs(int x,int y){
	q.push(make_pair(x,y));vis[x][y]=0;
	for(pair<int,int> now;!q.empty();){
		now=q.front();q.pop();
		a[(now.fi-1)*m+now.se-1]=comp(1,0);
		for(int i=0,X,Y;i<4;i++){
			X=now.fi+dx[i],Y=now.se+dy[i];
			if(vis[X][Y])vis[X][Y]=0,q.push(make_pair(X,Y));
		}
	}
}
int main(){
	n=read(),m=read(),nm=n*m;
	for(int i=1;i<=n;i++){
		scanf("%s", mp[i]+1);
		for(int j=1;j<=m;j++)if(mp[i][j]=='o')
			X1=min(X1,i),Y1=min(Y1,j),X2=max(X2,i),Y2=max(Y2,j);
	}
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
		if(mp[i][j]=='#')a[nm-((i-1)*m+j)]=comp(1,0);
		else if(mp[i][j]=='o')b[(i-X1)*m+j-Y1]=comp(1,0);
	}
	int k=0;for(N=1;N<=(nm<<1);N<<=1)k++;
	for(int i=0;i<N;i++)rev[i]=(rev[i>>1]>>1)|((i&1)<<(k-1));
	dft(a,1),dft(b,1);
	for(int i=0;i<N;i++)a[i]=a[i]*b[i];
	dft(a,-1);int W=n-(X2-X1),H=m-(Y2-Y1);
	for(int i=1;i<=W;i++)for(int j=1;j<=H;j++)
		if(a[nm-((i-1)*m+j)].a<0.5)vis[i][j]=1;
//	cout<<endl<<W<<" "<<H<<": "<<endl;
//	for(int i=1;i<=W;i++,cout<<endl)for(int j=1;j<=H;j++)cout<<vis[i][j]<<" ";
//	cout<<endl;
	for(int i=0;i<N;i++)a[i]=comp(0,0);
	bfs(X1,Y1);dft(a,1);
	for(int i=0;i<N;i++)a[i]=a[i]*b[i];
	dft(a,-1);
	for(int i=0;i<nm;i++)if(a[i].a>0.5)ans++;
	printf("%d\n", ans);
	return 0;
}
/*
4 5
....#
.o#.o
.o..o
..o..
*/
