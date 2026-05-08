#include<bits/stdc++.h>
#define _ 10005
#define __ 10005
#define MIN(a,b) a=min(a,b)
#define MAX(a,b) a=max(a,b)
#define rep(i,n) for(int i=1;i<n;i++)
using namespace std;
inline int read(){
	int x=0,f=1,ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[_],ans,b[_],c[__],f[__];
int qz[_],hz[_];//这个位置前最长偶回文串前缀,后缀.  
bool check(int l,int r){return (l>r)||(l+r+f[l+r]>r+r);}
int solve(int po){
	int top=0,ret=0,m=1;
	for(int i=po,j=po+1;i>=1&&j<=n;i--,j++)
		b[++top]=a[i],b[++top]=a[j];
	for(int i=1;i<=top;i++)c[++m]=b[i],c[++m]=-1;
	c[0]=-2,c[1]=-1,c[++m]=-3;
	int r=0,p=0;
	f[1]=1;
	for(int i=2;i<m;i++){
		f[i]=min(max(r-i,1),f[p*2-i]);
		while(c[i-f[i]]==c[i+f[i]])f[i]++;
		if(i+f[i]>r)r=i+f[i],p=i;
	}
	for(int i=0;i<=top+1;i++)qz[i]=0,hz[i]=m;
	for(int i=3;i<m;i+=2){
		if(f[i]==i)qz[f[i]-1]=f[i]-1;
		MIN(hz[(i+f[i]-1)>>1],i>>1);
	}
	for(int i=1;i<=top;i++)MAX(qz[i],qz[i-1]);
	for(int i=top;i>=1;i--)MIN(hz[i],hz[i+1]);
	for(int i=0;i<=top;i++){
		if(hz[i]>=i)hz[i]=0;
		else hz[i]=(i-hz[i])<<1;
	}
	for(int i=2;i<=top;i+=2)
		if(check(qz[i]+1,i)||check(1,i-hz[i]))ret++;
	return ret;
}
int main(){
	n=read();for(int i=1;i<=n;i++)a[i]=read();
	rep(i,n)ans+=solve(i);printf("%d\n", ans);
	return 0;
}
