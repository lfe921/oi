#include<bits/stdc++.h>
#define exit return 0;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define readin n=read();rep(i,1,n)a[i]=read();
#define add ans+=check()
#define getans b[1]=0;add;b[1]=1;add;
#define print printf("%d\n", ans);exit
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[10005],b[10005],ans;
bool check(){
	b[0]=0;rep(i,2,n+1){
		b[i]=a[i-1]-b[i-1]-b[i-2];
		if(b[i]>1||b[i]<0)exit
	}
	return b[n+1]==0;
}
int main(){readin getans print}
