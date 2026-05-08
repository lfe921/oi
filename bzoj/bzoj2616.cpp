#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define wxh 1000000007
using namespace std;
inline int read() {
	int x=0,f=1;
	char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
//f[x][z]=∑y:0->z f[x][z-y]*y!*C(n-z+y,y)*C(m,y)
//n 长     m 宽      .
int n,k,h[1000005];
ll jc[1000005],ine[1000010],jcc[1000010];
//ll c[1005][1005];
void init() {
	jc[0]=jc[1]=1;
	rep(i,2,1000000)jc[i]=jc[i-1]*i%wxh;
//	rep(i,0,1000) {
//		c[i][0]=1;
//		rep(j,1,i)c[i][j]=(c[i-1][j]+c[i-1][j-1])%wxh;
//	}
	ine[0]=ine[1]=jc[0]=jc[1]=jcc[0]=jcc[1]=1;
	for(int i=2;i<=1000000;i++)jc[i]=jc[i-1]*i%wxh,ine[i]=(wxh-ine[wxh%i]*(wxh/i)%wxh)%wxh,jcc[i]=jcc[i-1]*ine[i]%wxh;
}
inline ll C(int a,int b) {
    if(a<b)  return 0;
    return jc[a]*jcc[a-b]%wxh*jcc[b]%wxh;
}
int ch[1000005][2],fa[1000005],stk[1000005],top,tmp,root;
void build_a_tree() {
	rep(i,1,n) { //扫过n条矩形.
		while(top&&h[stk[top]]>h[i]) { //一直向左找.
			tmp=stk[top--];
			if(top&&h[stk[top]]>h[i])ch[stk[top]][1]=tmp,fa[tmp]=stk[top];
			else ch[i][0]=tmp,fa[tmp]=i;
		}
		stk[++top]=i;
	}
	for(; top>1; top--)ch[stk[top-1]][1]=stk[top],fa[stk[top]]=stk[top-1];
	root=stk[top];
}
ll dp[1005][1005],f[10005];//dp[i][j]:i之中放j个.
int dfs(int x){
	int ret=1;ll tmp;
	dp[x][0]=1;
	if(ch[x][0]){
		tmp=dfs(ch[x][0]);
		memset(f,0,sizeof(f));
		rep(i,0,ret)for(int j=0;j<=tmp&&i+j<=k;j++)(f[i+j]+=dp[x][i]*dp[ch[x][0]][j])%=wxh;
		ret+=tmp;
		rep(i,0,ret)dp[x][i]=f[i];
	}
	if(ch[x][1]){
		tmp=dfs(ch[x][1]);
		memset(f,0,sizeof(f));
		rep(i,0,ret)for(int j=0;j<=tmp&&i+j<=k;j++)(f[i+j]+=dp[x][i]*dp[ch[x][1]][j])%=wxh;
		ret+=tmp;
		rep(i,0,ret)dp[x][i]=f[i];
	}
	for(int i=min(k,ret);i>=0;i--){
		tmp=0;
	//	rep(j,0,i)(tmp+=dp[x][i-j]*jc[j]%wxh*c[ret-i+j][j]%wxh*c[h[x]-h[fa[x]]][j]%wxh)%=wxh;
    	rep(j,0,i)(tmp+=dp[x][i-j]*jc[j]%wxh*C(ret-i+j,j)%wxh*C(h[x]-h[fa[x]],j)%wxh)%=wxh;
		dp[x][i]=tmp;
	}
	return ret;
}
int main() {
	n=read(),k=read();
	rep(i,1,n)h[i]=read();
	init();
	build_a_tree();
//	for(int i=1;i<=n;i++){
//		cout<<i<<" "<<fa[i]<<" "<<ch[i][0]<<" "<<ch[i][1]<<endl;
//	}
//	cout<<root<<endl;
	dfs(root);
	printf("%lld\n", dp[root][k]);
}
/*
5 2
2 3 1 2 4
*/
