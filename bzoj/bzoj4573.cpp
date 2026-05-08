#include<bits/stdc++.h>
#define _ 200005
#define __ 800005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int N,M,n,tot,now,cnt;
int fa[_],b[_],c[_][2],ans[_],lf[_],rg[_],num[_],sum[_];
struct node{
	int pos,op,x,y;
}a[__];
bool cmp(node A,node B){return A.pos==B.pos?A.op<B.op:A.pos<B.pos;}
bool is_root(int x){return (!fa[x]||(c[fa[x]][0]!=x&&c[fa[x]][1]!=x));}
void MT(int x){sum[x]=sum[c[x][0]]+sum[c[x][1]]+num[x];}//MT
void rotate(int x){
	int f=fa[x],ff=fa[f];bool ls=(c[f][1]==x);
	if(!is_root(f))c[ff][c[ff][1]==f]=x;
	fa[x]=ff,fa[f]=x,fa[c[x][(c[f][1]!=x)]]=f;
	c[f][ls]=c[x][ls^1],c[x][ls^1]=f;
	MT(f);
}
void splay(int x){
	for(int f=fa[x],ff=fa[f];!is_root(x);rotate(x),f=fa[x],ff=fa[f])
		if(!is_root(f))rotate(((c[ff][0]==f)^(c[f][0]==x))?x:f);
	MT(x);
}
int access(int x){int y=0;for(;x;splay(x),c[x][1]=y,MT(x),y=x,x=fa[x]);return y;}
void cut(int x){
	access(x);splay(x);
	if(c[x][0])fa[c[x][0]]=0;c[x][0]=0;MT(x);
}
void link(int x,int y){splay(x);fa[x]=y;}
int main(){
	N=read(),M=read(),cnt=1;int aa,bb,cc,dd;
	num[n+1]=1,sum[++n]=1,b[cnt]=lf[1]=1,rg[1]=N;
	num[n+1]=0,sum[++n]=0,now=2,link(2,1);
	for(int i=1;i<=M;i++){
		aa=read();
		if(aa==0){
			lf[++cnt]=read(),rg[cnt]=read();
			num[n+1]=1,sum[++n]=1,b[cnt]=n;
			a[++tot]=(node){1,i-M,n,now};//接到上一个"1".  
		}
		else if(aa==1){
			bb=read(),cc=read(),dd=read();
			bb=max(bb,lf[dd]),cc=min(cc,rg[dd]);
			if(bb>cc)continue;
			num[n+1]=0,sum[++n]=0;
			if(bb>1)link(n,now);
			a[++tot]=(node){bb,i-M,n,b[dd]};
			a[++tot]=(node){cc+1,i-M,n,now};
			now=n;
		}
		else {
			dd=read(),bb=read(),cc=read();
			a[++tot]=(node){dd,i,b[bb],b[cc]};
		}
	}
	sort(a+1,a+1+tot,cmp);
	memset(ans,-1,sizeof(ans));
	for(int i=1,j=1;i<=N;i++){
		for(;j<=tot&&a[j].pos==i;j++){
			if(a[j].op>0){//询问操作.  
				access(a[j].x);splay(a[j].x);ans[a[j].op]=sum[a[j].x];
				aa=access(a[j].y);splay(a[j].y);ans[a[j].op]+=sum[a[j].y];
				access(aa);splay(aa);ans[a[j].op]-=2*sum[aa];//aa是lca.  
			}
			else {cut(a[j].x);link(a[j].x,a[j].y);}
		}
	}
	for(int i=1;i<=M;i++)if(ans[i]!=-1)printf("%d\n", ans[i]);
	return 0;
}
/*
5 5
0 1 5
1 2 4 2
0 1 4
2 1 1 3
2 2 1 3
*/
