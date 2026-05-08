#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int a[105],b[105],c[105],m;
char n[105];
void chu(){
	for(int i=m;i;a[i]>>=1,i--)
		if(i&&(a[i]&1))a[i-1]+=10;
	for(;m&&!a[m];m--);
}
void jia(int *b,int *c){
	for(int i=1,tmp=0;i<=c[0]||tmp;b[i]%=10,i++)
		b[i]+=c[i]+tmp,tmp=b[i]/10;
	b[0]=max(b[0],c[0]);
	for(;b[b[0]+1];b[0]++);
}
int main(){
	for(int T=read();T--;){
		memset(b,0,sizeof(b));
		memset(c,0,sizeof(c));
		scanf("%s", n);
		m=strlen(n);
		for(int i=0;i<m;i++)
			a[m-i]=n[i]-'0';
		b[0]=b[1]=1;
		for(;m;chu())
			(a[1]&1)?jia(c,b):jia(b,c);
		for(int i=c[0];i;i--)putchar(c[i]+'0');
		puts("");
	}
	return 0;
}
