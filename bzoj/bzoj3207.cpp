#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,k,a[200005],l[200005],r[200005];
vector<int> v;
map<vector<int>,int> mp;
int main(){
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++){
		a[i]=read();
		if(i<=k)v.push_back(a[i]);
	}
	mp[v]=1;
	l[1]=1,r[1]=k;
	for(int i=2;i<=n&&i<=n-k+1;i++){
		v.erase(v.begin());
		v.push_back(a[i+k-1]);
		mp[v]=i;
		l[i]=i,r[i]=i+k-1;
	}
	for(;m--;){
		int x=read(),y=read();
		vector<int> tmp;
		for(int i=1;i<=k;i++){
			int temp=read();
			tmp.push_back(temp);
		}
		int z=mp[tmp];
		if(x<=l[z]&&y>=r[z])puts("No");
		else puts("Yes");
	}
}
//正经写法: 
/*
将原数字串hash后扔进可持久化线段树，将询问hash后查询
*/ 
/*
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#define rep(i,l,r) for(int i=l; i<=r; i++)
#define clr(x,y) memset(x,y,sizeof(x))
#define travel(x) for(Edge *p=last[x]; p; p=p->pre)
using namespace std;
typedef unsigned long long ull;
const ull INF = 18446744073709551615UL;
const int maxn = 200010;
inline int read(){
    int ans = 0, f = 1;
    char c = getchar();
    for(; !isdigit(c); c = getchar())
    if (c == '-') f = -1;
    for(; isdigit(c); c = getchar())
    ans = ans * 10 + c - '0';
    return ans * f;
}
int n,m,k,l,r,cnt=0,rt[maxn],a[maxn],tmp[maxn],son[maxn*40][2],sum[maxn*40];
ull h[maxn];
void insert(ull l,ull r,int x,int &y,ull v){
    y = ++cnt;
    sum[y] = sum[x] + 1;
    if (l == r) return;
    son[y][0] = son[x][0]; son[y][1] = son[x][1];
    ull mid = (l >> 1) + (r >> 1);
    if ((l & 1) && (r & 1)) mid++;
    int d = v > mid;
    if (d) insert(mid+1,r,son[x][1],son[y][1],v);
    else insert(l,mid,son[x][0],son[y][0],v);
}
bool query(int x,int y,ull v){
    ull l = 0, r = INF;
    while (l < r){
        ull mid = (l >> 1) + (r >> 1);
        if ((l & 1) && (r & 1)) mid++;
        int d;
        if (v > mid) l = mid + 1, d = 1;
        else r = mid, d = 0;
        x = son[x][d]; y = son[y][d];
    }
    return sum[y] - sum[x] == 0;
}
int main(){
    n = read(); m = read(); k = read();
    rep(i,1,n) a[i] = read();
    rep(i,1,n) h[i] = h[i-1] * 107 + a[i];
    ull p = 1; rep(i,1,k) p *= 107;
    rep(i,k,n) insert(0,INF,rt[i-1],rt[i],h[i] - h[i-k] * p);
    rep(i,1,m){
        l = read(); r = read();
        rep(j,1,k) tmp[j] = read();
        ull htmp = 0;
        rep(j,1,k) htmp = htmp * 107 + tmp[j];
        printf(query(rt[l+k-2],rt[r],htmp) ? "Yes\n" : "No\n");
    }
    return 0;
}
*/
