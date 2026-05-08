#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
#define _ 25
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,cnt,l,r,x[_],y[_],sx[_],sy[_];
ll jc[_],c[_][_],ans;
char s[_];
void dfs2(int pos,int tot){//当前考虑到第pos个黑点，至少有tot个黑点被染色. 
//注意：这里的tot和下面的tot不一样，这里是说至少有tot个被染色， 因此可以快速地算出来. 
//而下面的tot则是说确定了有tot个没被染色，其它没被染. 
//这里快速算出“至少”后，就可以快速用容斥算出“一定”的方案数.  
	if(pos==cnt+1){
		int a=n-l-tot,b=m-r-tot;if(a<b)swap(a,b);
		int tmp=1ll*c[a][b]*jc[b]%mod*jc[b+tot]%mod;
		if(tot&1) tmp=mod-tmp;//容斥.  
		(ans+=tmp)%=mod;
	}
	else {
		dfs2(pos+1,tot);
		if(sx[x[pos]]||sy[y[pos]])return;
		sx[x[pos]]++;sy[y[pos]]++;
		dfs2(pos+1,tot+1);
		sx[x[pos]]--;sy[y[pos]]--;
	}
}
void dfs(int pos,int tot){//当前考虑到了第pos个黑点，一定有tot个没被染色.  
	if(pos==cnt+1){
		l=0,r=0;
		for(int i=1;i<=n;i++) l+=(sx[i]>0);
		for(int j=1;j<=m;j++) r+=(sy[j]>0);
		if(!tot||(l*r==tot&&n-l==m-r)) dfs2(1,0);
	}
	else {
		dfs(pos+1,tot);
		sx[x[pos]]++;sy[y[pos]]++;
		dfs(pos+1,tot+1);
		sx[x[pos]]--;sy[y[pos]]--;
	}
}
int main(){
	int T=read();
	jc[0]=c[0][0]=1;
	for(int i=1;i<=20;i++)jc[i]=jc[i-1]*i%mod;
	for(int i=1;i<=20;i++){
		c[i][0]=1;
		for(int j=1;j<=i;j++)c[i][j]=(c[i-1][j-1]+c[i-1][j])%mod;
	}
	while(T--){
		n=read(),m=read(),ans=0,cnt=0;
		for(int i=1;i<=n;i++) {
			gets(s+1);
			for(int j=1;j<=m;j+=2)if(s[j]=='B')x[++cnt]=i,y[cnt]=j;
		}
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
