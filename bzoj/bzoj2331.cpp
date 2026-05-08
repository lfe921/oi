//https://www.cnblogs.com/dedicatus545/p/8630522.html
#include<bits/stdc++.h>
#define mod 20110520
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
int n,m,a[105][105],now,pre;
int f[2][200000];
namespace Hash_Map{
	int tot[2],head[50000];
	int nxt[200000],hash[2][200000];
	void adde(int t,int w){
		int x=t%50000;
		for(int i=head[x];i;i=nxt[i])
			if(hash[now][i]==t)
				{add(f[now][i],w);return;}
		f[now][++tot[now]]=w,hash[now][tot[now]]=t;
		nxt[tot[now]]=head[x],head[x]=tot[now];
	}
}
using namespace Hash_Map;
void Plug_Dp(){
	tot[now]=1,hash[now][1]=0,f[now][1]=1;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=tot[now];j++)
			hash[now][j]=(hash[now][j]<<2)&((1<<((m+1)<<1))-1);
		for(int j=1;j<=m;j++){
			pre=now,now^=1,tot[now]=0; 
			memset(head,0,sizeof(head));
			memset(f[now],0,sizeof(f[now]));
			int s,value,p,q;
			for(int k=1; k<=tot[pre]; k++)if(f[pre][k]) {
				s=hash[pre][k],value=f[pre][k];
				p=(s>>((j-1)<<1))&3,q=(s>>(j<<1))&3;
				if(!a[i][j]) {
					if(!p&&!q) adde(s,value);
				} else if(!p&&!q) {
					if(a[i+1][j]==1) adde(s+(1<<((j-1)<<1)),value);
					if(a[i][j+1]==1) adde(s+(1<<(j<<1)),value);
					if(a[i+1][j]==1&&a[i][j+1]==1) adde(s+(2<<((j-1)<<1))+(2<<(j<<1)),value);
				} else if(!p) {
					s-=(1<<(j<<1))*q;
					if(q==1) {
						if(a[i+1][j]==1) adde(s+(1<<((j-1)<<1)),value);
						if(a[i][j+1]==1) adde(s+(2<<(j<<1)),value);
					} else {
						adde(s,value);
						if(a[i+1][j]==1) adde(s|(2<<((j-1)<<1)),value);
					}
				} else if(!q) {
					s-=(1<<((j-1)<<1))*p;
					if(p==1) {
						if(a[i+1][j]==1) adde(s+(2<<((j-1)<<1)),value);
						if(a[i][j+1]==1) adde(s+(1<<(j<<1)),value);
					} else {
						adde(s,value);
						if(a[i][j+1]==1) adde(s+(2<<(j<<1)),value);
					}
				} else if(p==1&&q==1) {
					s-=((1<<((j-1)<<1))+(1<<(j<<1)));
					adde(s,value);
				}
			}
		}
	}
}
int main(){
	n=read(),m=read();char C;
	memset(a,127,sizeof(a));
	if(n>m){
		for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
			for(C=getchar();C!='*'&&C!='_';C=getchar());
			a[i][j]=(C=='_');
		}
	}
	else {
		for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
			for(C=getchar();C!='*'&&C!='_';C=getchar());
			a[j][i]=(C=='_');
		}
		n^=m^=n^=m;
	}
	Plug_Dp();
	printf("%d\n", f[now][1]);
	return 0;
}
