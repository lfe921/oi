#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define inf 1e9
using namespace std;
fastread
int n,m,aa,bb,cc,tot,head[10005];
struct edge{
	int t,nxt,dis;
}e[20005];
void adde(int f,int t,int d){
	e[++tot]=(edge){t,head[f],d};
	head[f]=tot;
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
	n=read(),m=read();
	rep(i,1,n-1){
		aa=read(),bb=read(),cc=read();
		adde(aa,bb,cc),adde(bb,aa,cc);
	}
    minn=INF; size=n; getroot(1,1);
    work(root);
    rep(i,1,m)printf(num[read()]?"AYE\n":"NAY\n");
}
