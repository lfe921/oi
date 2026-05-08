#include<bits/stdc++.h>
#define maxn 100005
#define  foor for(int i = 31, bit, rt = 1 ; (bit = ((x >> i) & 1)), i >= 0 ; i --)
using namespace std;
int ch[maxn*35][2],cnt[maxn*35],tot=1;
void ins(int x) {
	foor{
		if(!ch[rt][bit]) ch[rt][bit]=++tot;
		cnt[rt=ch[rt][bit]] ++;
	}
}
int kth(int x) {
	int ret=0;
	foor{
		if(x>cnt[ch[rt][0]]) x-=cnt[ch[rt][0]],rt=ch[rt][1],ret|=1<<i;
		else rt=ch[rt][0];
	}
	return ret;
}
int n,q;
int main() {
	scanf("%d%d", &n, &q);
	for(int i=1,x;i<=n;i++) {
		scanf("%d", &x);
		ins(x);
	}
	for(int i=1,x,y;i<=q;i++) {
		scanf("%d%d", &x, &y);
		if(x==1) {
			printf("%d\n", kth(n - y + 1));
		} else {
			n ++;
			ins(y);
		}
	}
}
/*Ê÷×´Êý×é
#include <algorithm>
#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <cmath>
#include <queue>
#include <cmath>
#define LL long long
#define mp make_pair
#define pb push_back
using namespace std;
int n,m,tot;
struct BIT {
	int s[200200],sum;
	void add(int p) {
		for(int i=p; i<=tot; i+=i&(-i))s[i]++;
		sum++;
	}
	int query(int p) {
		int rtn=0;
		for(int i=p; i; i-=i&(-i))rtn+=s[i];
		return rtn;
	}
} S;
struct Qry {
	int c,v;
};
vector<Qry>q;
int a[200005],num[200005];
int main() {
	scanf("%d%d",&n,&m);
	for(int i=1; i<=n; i++)
		scanf("%d",&a[i]),num[++num[0]]=a[i];
	for(int i=1; i<=m; i++) {
		int x,y;
		scanf("%d%d",&x,&y);
		if(x==2)num[++num[0]]=y;
		q.pb({x,y});
	}
	sort(num+1,num+1+num[0]);
	num[0]=unique(num+1,num+1+num[0])-num-1;
	tot=num[0];
	for(int i=1; i<=n; i++) {
		int rnk=lower_bound(num+1,num+1+num[0],a[i])-num;
		S.add(rnk);
	}
	for(int i=0; i<m; i++) {
		if(q[i].c==1) {
			int l=1,r=tot;
			while(l<r) {
				int mid=l+r>>1;
				if(S.sum-S.query(mid)>=q[i].v)l=mid+1;
				else r=mid;
			}
			printf("%d\n",num[l]);
		} else {
			int rnk=lower_bound(num+1,num+1+num[0],q[i].v)-num;
			S.add(rnk);
		}
	}
}*/
