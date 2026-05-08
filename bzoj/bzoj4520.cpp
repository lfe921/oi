#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<cctype>
#include<queue>
#define ll long long
using namespace std;
inline int read() {
    int x=0,f=1;
    char ch=getchar();
    for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
    for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,k,ck,rt,Q[2];//ck:是横还是纵.
priority_queue<ll,vector<ll>,greater<ll> > q;
struct k_D_tree {
    int dis[2],son[2],mx[2],mn[2];//位置，儿子，管辖区间.
} t[100005];
bool cmp(k_D_tree A,k_D_tree B) {
    return A.dis[ck]<B.dis[ck];
}
void k_D_build(int &root,int l,int r,int hz) { //当前根节点，左，右，是横还是纵.
    int mid=(l+r)>>1;
    root=mid,ck=hz;
    nth_element(t+l,t+mid,t+r+1,cmp);
    t[root].mx[0]=t[root].mn[0]=t[root].dis[0];
    t[root].mx[1]=t[root].mn[1]=t[root].dis[1];
    if(l<mid)k_D_build(t[root].son[0],l,mid-1,hz^1);
    if(mid<r)k_D_build(t[root].son[1],mid+1,r,hz^1);
    if(t[root].son[0]) {
        t[root].mx[0]=max(t[root].mx[0],t[t[root].son[0]].mx[0]);
        t[root].mn[0]=min(t[root].mn[0],t[t[root].son[0]].mn[0]);
        t[root].mx[1]=max(t[root].mx[1],t[t[root].son[0]].mx[1]);
        t[root].mn[1]=min(t[root].mn[1],t[t[root].son[0]].mn[1]);
    }
    if(t[root].son[1]) {
        t[root].mx[0]=max(t[root].mx[0],t[t[root].son[1]].mx[0]);
        t[root].mn[0]=min(t[root].mn[0],t[t[root].son[1]].mn[0]);
        t[root].mx[1]=max(t[root].mx[1],t[t[root].son[1]].mx[1]);
        t[root].mn[1]=min(t[root].mn[1],t[t[root].son[1]].mn[1]);
    }
}
ll fang(ll x) {return (ll)x*x;}
ll calc(int x) {
    if(x==0)return 0;
    return max(fang(t[x].mx[0]-Q[0]),fang(t[x].mn[0]-Q[0]))+max(fang(t[x].mx[1]-Q[1]),fang(t[x].mn[1]-Q[1]));
}
void query(int x) {
    ll dis=fang(t[x].dis[0]-Q[0])+fang(t[x].dis[1]-Q[1]);
	if(dis>q.top()) {
		q.pop();
		q.push(dis);
	}
	ll disl=calc(t[x].son[0]),disr=calc(t[x].son[1]);
	if(disl>disr) {
		if(disl>q.top())query(t[x].son[0]);
		if(disr>q.top())query(t[x].son[1]);
	} else {
		if(disr>q.top())query(t[x].son[1]);
		if(disl>q.top())query(t[x].son[0]);
	}
}
int main() {
    n=read(),k=read();
    for(int i=1; i<=n; i++)t[i].dis[0]=read(),t[i].dis[1]=read();
    k_D_build(rt,1,n,0);
    for(int i=1; i<=(k*2); i++)q.push(0);
    for(int i=1; i<=n; i++) {
        Q[0]=t[i].dis[0],Q[1]=t[i].dis[1];
        query(rt);
    }
    printf("%lld\n", q.top());
    return 0;
}
