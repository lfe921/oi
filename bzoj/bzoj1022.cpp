#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int main(){
	for(int T=read(),n,sg,tag;T--;){
		n=read(),sg=tag=0;
		for(int i=1,x;i<=n;i++)
			x=read(),sg^=x,tag|=(x!=1);//flag==1:x²»È«Îª1. 
		if((sg==0&&!tag)||(sg&&tag))puts("John");
		else puts("Brother");
	}
	return 0;
}
