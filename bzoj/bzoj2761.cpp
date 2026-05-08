#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define mod 58631
using namespace std;
fastread
int n,cnt,head[58632],ans[50005];
struct data{
	int val,nxt;
}e[50005];
void insert(int x,int val) {
	e[++cnt]=(data){val,head[x]};
	head[x]=cnt;
}
bool add(int x) {
	int sum=0,t=x;
	if(t<0)t=-t;
	for(;t;t/=10)sum=(sum+(t%10))*(t%10)%mod;
	for(int i=head[sum];i;i=e[i].nxt)
		if(e[i].val==x)return 0;
	insert(sum,x);
	return 1;
}
int main() {
	int rd(T);
	while(T--) {
		memset(head,0,sizeof(head));
		cnt=0,ans[0]=0,rd(n);
		rep(i,1,n) {
			int rd(x);
			if(add(x))ans[++ans[0]]=x;
		}
		rep(i,1,ans[0]-1)printf("%d ",ans[i]);
		printf("%d\n",ans[ans[0]]);
	}
	return 0;
}
/*
2
11
1 2 18 3 3 19 2 3 6 5 4
6
1 2 3 4 5 6
*/
/*treap
#include<bits/stdc++.h>
#define _ 50005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,sz,root;
struct treap{
	int l,r,rnd,val;
}t[_];
void rturn(int &id){
	int ls=t[id].l;t[id].l=t[ls].r;
	t[ls].r=id,id=ls;
}
void lturn(int &id){
	int rs=t[id].r;t[id].r=t[rs].l;
	t[rs].l=id,id=rs;
}
bool have=0;
void ins(int &id,int v){
	if(!id){
		id=++sz,t[id].val=v,t[id].rnd=rand();
		return;
	}
	if(t[id].val==v){have=1;return;}
	else if(t[id].val>v){
		ins(t[id].l,v);
		if(t[t[id].l].rnd<t[id].rnd)rturn(id);
	}
	else {
		ins(t[id].r,v);
		if(t[t[id].r].rnd<t[id].rnd)lturn(id);
	}
}
int main(){
	for(int T=read();T--;puts("")){
		memset(t,0,sizeof(t));root=sz=have=0;
		for(int n=read(),i=1,tmp;i<=n;i++,have=0){
			tmp=read();ins(root,tmp);
			if(!have)printf("%d ", tmp);
		}
	}
	return 0;
}
*/
