#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define maxn 1200005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
} 
int n,u[maxn],ans[maxn],cnt[maxn],tot,siz[maxn];
void init1(){
	rep(i,2,n)u[i]=(u[i]+19940105)%(i-1)+1;
}
void init2(){
	memset(siz,0,sizeof(siz));
	memset(cnt,0,sizeof(cnt));
	for(int i=n;i;i--)
		siz[u[i]]+=++siz[i];
	rep(i,1,n)cnt[siz[i]]++;
}
int main(){
	n=read();
	if(n==1){
		rep(i,1,10)cout<<"Case #"<<i<<":\n1\n";
		return 0;
	}
	rep(i,2,n)u[i]=read();
	rep(i,2,(n>>1))if(!(n%i))ans[++tot]=i;
	for(int Case=1;Case<=10;Case++){
		if(Case!=1)init1();init2();
		printf("Case #%d:\n", Case);
		printf("1\n");
		rep(i,1,tot){
			int ret=0;
			for(int j=ans[i];j<=n;j+=ans[i])ret+=cnt[j];
			if(ret==n/ans[i])printf("%d\n", ans[i]);
		}
		printf("%d\n", n);
	}
	return 0;
}
