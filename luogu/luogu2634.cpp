#include<bits/stdc++.h>
#define maxn 400005
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define fored(x) for(int i=head[x];i;i=e[i].nxt)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='0')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,k,u,v,l,tot,head[400005],stk[3];
struct edge{
	int t,nxt,dis;
}e[400005];
void addeg(int u,int v,int l){
	e[++tot]=(edge){v,head[u],l};
	head[u]=tot;
}
struct anss{
	int num,id;//最大子树的顶点数,顶点编号 
}zx;//重心 
int siz[400005];bool iszx[400005];
void MIN(anss &a,anss b){
	if(b.num<a.num)a=b;
	else if(b.num==a.num)a.id=min(a.id,b.id);
}
anss get_zx(int x,int pa,int large/*子树大小*/){
	anss ret;int all=1,maxsiz=0;
	ret.num=INT_MAX,ret.id=-1;
	fored(x) if(e[i].t!=pa&&!iszx[e[i].t]){
		MIN(ret,get_zx(e[i].t,x,large));
		maxsiz=max(maxsiz,siz[e[i].t]);
		all+=siz[e[i].t];
	}
	maxsiz=max(maxsiz,large-all);
	if(ret.num>maxsiz) ret=(anss){maxsiz,x};
	else if(ret.num==maxsiz&&ret.id>x)ret=(anss){maxsiz,x};
	return ret;
} 
int get_siz(int x,int pa){
	int all=1;
	fored(x) if(e[i].t!=pa&&!iszx[e[i].t])
		all+=get_siz(e[i].t,x);
	return siz[x]=all;
}
int tot2,d[400005],tot3;
void get_dis(int x,int pa,int ddis){
	d[tot2++]=ddis;
	fored(x) if(e[i].t!=pa&&!iszx[e[i].t])
		get_dis(e[i].t,x,(ddis+e[i].dis)%3);
}
int ans=0;
void get_pair(int x){
	for(int i=tot3;i<tot2;i++)ans+=stk[(3-d[i])%3];
	for(int i=tot3;i<tot2;i++)stk[d[i]]++;
}
void go(int x){
	get_siz(x,-1);
	int zx=get_zx(x,-1,siz[x]).id;iszx[zx]=1;
	fored(zx) if(!iszx[e[i].t]) go(e[i].t);
	tot3=1;d[tot3]=0;
	fored(zx) if(!iszx[e[i].t]){
		tot3=tot2;
		get_dis(e[i].t,zx,e[i].dis);
		get_pair(zx);
	}
	stk[1]=stk[2]=0;stk[0]=1;
	iszx[zx]=0;
}
int main(){
	n=read();stk[0]=1;
	rep(i,1,n-1){
		u=read(),v=read(),l=read()%3;
		addeg(u,v,l),addeg(v,u,l);
	}
	go(1);
	ans=(ans<<1)+n;
	int gcdd=__gcd(ans,n*n);
	printf("%d/%d\n",ans/gcdd,n*n/gcdd);
	return 0;
}
/*
5
1 2 1
1 3 2
1 4 1
2 5 3
*/ 
