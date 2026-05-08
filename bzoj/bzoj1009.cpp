#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxn 100005
using namespace std;
fastread
int n,m,mod,nxt[25],a[25][25],b[25][25];
char ch[25];
void readin(){rd(n),rd(m),rd(mod);scanf("%s",ch+1);}
void kmp_getnxt(){
	int tmp=0;
	rep(i,2,m){
		while(tmp>0&&ch[tmp+1]!=ch[i])tmp=nxt[tmp];
		if(ch[tmp+1]==ch[i])tmp++;
		nxt[i]=tmp;
	}
}
void init(){
	rep(i,0,m-1)rep(j,0,9){
		int tmp=i;
		while(tmp>0&&ch[tmp+1]-'0'!=j)tmp=nxt[tmp];
		if(ch[tmp+1]-'0'==j)tmp++;
		if(tmp!=m)b[tmp][i]=(b[tmp][i]+1)%mod;
	}
	rep(i,0,m-1)a[i][i]=1;
}
void mul(int a[25][25],int b[25][25],int ans[25][25]) {
	int tmp[25][25];
	rep(i,0,m-1)rep(j,0,m-1){
		tmp[i][j]=0;
		rep(k,0,m-1)(tmp[i][j]+=a[i][k]*b[k][j])%=mod;
	}
	rep(i,0,m-1)rep(j,0,m-1)ans[i][j]=tmp[i][j];
}
void quick_pow(){
	while(n){
		if(n&1)mul(a,b,a);
		mul(b,b,b);
		n>>=1;
	}
}
void put(){
	int sum=0;
	rep(i,0,m-1)(sum+=a[i][0])%=mod;
	printf("%d",sum);
}
int main() {
	readin();
	kmp_getnxt();
	init();
	quick_pow();
	put();
	return 0;
}
