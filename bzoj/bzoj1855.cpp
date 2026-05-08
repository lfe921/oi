#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,mxp,w,f[2005][2005],ans;
struct node{
	int ap,bp,as,bs;
	void in(){ap=read(),bp=read(),as=read(),bs=read();}
}a[2005];
struct queue_{
	int id,v;
}q[2005];//单调队列里保存的就是(j,f[w][j]+ap[i]*j(-bp[i]*j))这个二元组. 
int main(){
	n=read(),mxp=read(),w=read();
	for(int i=1;i<=n;i++)a[i].in();
	memset(f,-0x3f,sizeof(f));
	for(int i=1;i<=n;i++){
		for(int j=0;j<=a[i].as;j++)f[i][j]=-a[i].ap*j;
		for(int j=0;j<=mxp;j++)f[i][j]=max(f[i][j],f[i-1][j]);
		if(i<=w)continue;int j,hd=0,tl=0;
		for(j=0;j<=mxp;j++){//buy
			for(;hd<tl&&q[hd].id<j-a[i].as;hd++);
			for(;hd<tl&&q[tl-1].v<=f[i-w-1][j]+j*a[i].ap;tl--);
			q[tl++]=(queue_){j,f[i-w-1][j]+a[i].ap*j};
			if(hd<tl)f[i][j]=max(f[i][j],q[hd].v-a[i].ap*j);
		}
		for(hd=tl=0,j=mxp;j>=0;j--){//sell
			for(;hd<tl&&q[hd].id>j+a[i].bs;hd++);
			for(;hd<tl&&q[tl-1].v<=f[i-w-1][j]+j*a[i].bp;tl--);
			q[tl++]=(queue_){j,f[i-w-1][j]+a[i].bp*j};
			if(hd<tl)f[i][j]=max(f[i][j],q[hd].v-a[i].bp*j);
		}
		ans=max(ans,f[i][0]);
	}
	printf("%d\n", ans);
	return 0;
}
