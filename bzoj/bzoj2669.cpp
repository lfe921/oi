#include<bits/stdc++.h>
#define ll long long
#define mod 12345678
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
    #define BUFSIZE 5000000
    namespace fob {char b[BUFSIZE]={},*f=b,*g=b+BUFSIZE-2;}
    #define pob (fwrite(fob::b,sizeof(char),fob::f-fob::b,stdout),fob::f=fob::b,0)
    #define pc(x) (*(fob::f++)=(x),(fob::f==fob::g)?pob:0)
    namespace ib {char b[100];}
    struct foce {~foce() {pob; fflush(stdout);}} _foce;
    inline void pint(int x,bool fg=1){
        if(x==0) {pc(48);pc('\n'); return;}
        if(x<0) {pc('-'); x=-x;} 
        char *s=ib::b;
        while(x) *(++s)=x%10, x/=10;
        while(s!=ib::b) pc((*(s--))+48);
        if(fg)pc('\n');else pc(' ');
    }
}
void test(){
	for(int i=0;i<8;i++){
		cout<<i<<": "<<(~i)<<" ";
		for(int j=1;j<=3;j++)cout<<((~i)&(1<<(j-1)))<<" ";
		cout<<endl;
	}
}
int n,m,ans;
char ss[5][8];bool v[5][8];
int dx[8]={1,0,-1,0,1,-1,1,-1};
int dy[8]={0,1,0,-1,1,-1,-1,1};
int f[30][1<<8],p[1<<8],po[10][2];
int DP(){
	memset(f,0,sizeof(f));
	memset(p,0,sizeof(p));int tp=0;
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)
		if(ss[i][j]=='X')po[++tp][0]=i,po[tp][1]=j;
	for(int s=0;s<(1<<tp);s++){
		memset(v,0,sizeof(v));
		for(int i=1;i<=tp;i++)
			if(!(s&(1<<(i-1))))v[po[i][0]][po[i][1]]=1;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++){
				for(int k=0;k<8;k++)
					if(v[i+dx[k]][j+dy[k]])goto no;
				if(!v[i][j])p[s]++;no:;
			}
	}
//	cout<<"finish"<<endl;
	f[0][0]=1;
	for(int i=1;i<=n*m;i++){
		for(int j=0;j<(1<<tp);j++){
			(f[i][j]+=(ll)f[i-1][j]*max(p[j]-i+1,0))%=mod;
			for(int k=1;k<=tp;k++)if(j&(1<<(k-1)))
				(f[i][j]+=f[i-1][j^(1<<(k-1))])%=mod;
		//	cout<<"dp_"<<i<<" "<<j<<endl;
		}
	}
//	cout<<"finally finished"<<endl;
	return f[n*m][(1<<tp)-1];
}
void dfs(int x,int y,int op){//×ø±ê£¬ÈÝ³âËùÓÃ. 
//	cout<<"dfs_"<<x<<" "<<y<<" "<<op<<endl;
	if(y==m+1){dfs(x+1,1,op);return;}
	if(x==n+1){
		(ans+=DP()*op)%=mod;
	//	cout<<"ummm1"<<endl;
		return;
	//	cout<<"ummm2"<<endl;
	}
	dfs(x,y+1,op);
//	cout<<"end? "<<x<<" "<<y<<" "<<op<<endl;
	for(int i=0;i<8;i++)
		if(ss[x+dx[i]][y+dy[i]]=='X')return;
	if(ss[x][y]!='X'){
		ss[x][y]='X';
		dfs(x,y+1,(-1)*op);
		ss[x][y]='.';
	}
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();//test();
	for(int i=1;i<=n;i++)scanf("%s", ss[i]+1);
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)
		if(ss[i][j]=='X')for(int k=0;k<8;k++)
			if(ss[i+dx[k]][j+dy[k]]=='X')return puts("0"),0;
	dfs(1,1,1);
	printf("%d\n", (ans+mod)%mod);
	return 0;
}
