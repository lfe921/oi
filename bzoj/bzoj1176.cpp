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
#define inf 1000000000
#define pa pair<int,int>
using namespace std;
fastread
int s,w,m,ans[10005],t[2000005];
struct que {
	int x,y,val,pos,id,opt;
} q[200005],tmp[200005];
int lbt(int x){return (x&(-x));}
bool cmp(que A,que B){
	if(A.x==B.x)return A.y==B.y?A.opt<B.opt:A.y<B.y;
	return A.x<B.x;
}
void addquery() {
	int rd(x1),rd(y1),rd(x2),rd(y2),pos=++ans[0];
	q[++m]=(que){x1-1,y1-1,1,pos,m,1};
	q[++m]=(que){x2,y2,1,pos,m,1};
	q[++m]=(que){x1-1,y2,-1,pos,m,1};
	q[++m]=(que){x2,y1-1,-1,pos,m,1};
}
void add(int x,int val){
	for(int i=x;i<=w;i+=lbt(i))t[i]+=val;
}
int query(int x){
	int ret=0;
	for(int i=x;i;i-=lbt(i))ret+=t[i];
	return ret;
}
void cdq(int l,int r){
	if(l==r)return;
	int mid=(l+r)>>1,t1=l,t2=mid+1;
	rep(i,l,r){
		if(q[i].id<=mid&&!q[i].opt)add(q[i].y,q[i].val);
		if(q[i].id>mid&&q[i].opt)ans[q[i].pos]+=q[i].val*query(q[i].y); 
	}
	rep(i,l,r)if(q[i].id<=mid&&!q[i].opt)add(q[i].y,-q[i].val);
	rep(i,l,r){
		if(q[i].id<=mid)tmp[t1++]=q[i];
		else tmp[t2++]=q[i];
	}
	rep(i,l,r)q[i]=tmp[i];
	cdq(l,mid);cdq(mid+1,r);
}
int main() {
	rd(s),rd(w);
	while(1) {
		int rd(opt);
		if(opt==1) {
			q[++m].id=m;
			rd(q[m].x),rd(q[m].y),rd(q[m].val);
		} 
		else if(opt==2)addquery();
		else break;
	}
	sort(q+1,q+m+1,cmp);
	cdq(1,m);
	rep(i,1,ans[0])printf("%d\n", ans[i]);
	return 0;
}
