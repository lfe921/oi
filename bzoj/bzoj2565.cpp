#include<bits/stdc++.h>
#define _ 100005
#define __ 200005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
char a[_],s[__];
int m,n,mxr=-1,pos,f[__],l[__],r[__],ans;
int main(){
	scanf("%s", a);m=strlen(a);
	for(int i=0;i<m;i++)s[++n]='*',s[++n]=a[i];
	s[0]='$',s[++n]='*',s[++n]='&';
	for(int i=1;i<n;i++){
		f[i]=mxr>i?min(mxr-i+1,f[pos*2-i]):1;
		while(s[i+f[i]]==s[i-f[i]])f[i]++;
		if(i+f[i]-1>mxr)pos=i,mxr=i+f[i]-1;
		r[i-f[i]+1]=max(r[i-f[i]+1],f[i]-1);
		l[i+f[i]-1]=max(l[i+f[i]-1],f[i]-1);
	}
	for(int i=1;i<=n-1;i+=2)r[i]=max(r[i],r[i-2]-2);
	for(int i=n-1;i>=1;i-=2)l[i]=max(l[i],l[i+2]-2);
	for(int i=1;i<n;i+=2)if(l[i]&&r[i])ans=max(ans,l[i]+r[i]);
	return printf("%d\n", ans),0;
}
