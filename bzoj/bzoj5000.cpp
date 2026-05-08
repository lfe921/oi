/*
f[i][j][k]表示从i号点沿j字母走2k步的收益.
fa[i][j][k]表示从i号点沿j字母走2k步后的位置.
f[i][j][k]=f[i][j][k-1]+f[fa[i][j][k-1]][j][k-1]
fa[i][j][k]=fa[fa[i][j][k-1]][j][k-1]
*/
#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())(fu|=(ch=='-'));
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,K,mod,len,now=1,ans;
int f[10005][26][32],fa[10005][26][32];
char s[120005];
int add(int x){return x<mod?x:x-mod;}
int main() {
	n=read(),K=read();
	for(int i=1;i<=n;i++)
		for(int j=0;j<K;j++)
			fa[i][j][0]=read(),f[i][j][0]=read();
	scanf("%s", s),len=strlen(s),mod=read();
	for(int k=1;k<=31;k++)for(int i=1;i<=n;i++)for(int j=0;j<K;j++){
		fa[i][j][k]=fa[fa[i][j][k-1]][j][k-1];
		f[i][j][k]=add(f[i][j][k-1]+f[fa[i][j][k-1]][j][k-1]);
	}
	for(int i=0,tmp,temp;i<len;i++){
		if(s[i]=='['){
			tmp=0,i++;
			for(;s[i]>='0'&&s[i]<='9';i++)tmp=tmp*10+s[i]-'0';
			temp=s[i]-'A';
			for(int j=31;j>=0;j--)if((1LL<<j)<=tmp){
				tmp-=(1LL<<j),ans=add(ans+f[now][temp][j]),now=fa[now][temp][j];
			}
			i++;
		} 
		else {
			ans=add(ans+f[now][s[i]-'A'][0]),now=fa[now][s[i]-'A'][0];
		}
	//	cout<<"Ans_"<<ans<<endl;
	}
	printf("%d\n", ans);
	return 0;
}
