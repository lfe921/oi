#include<bits/stdc++.h>
#define _ 100005
#define __ 200005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,fa[__],s[__];
struct query {
	int i,j,e;
} q[_];
int find(int x) {return x==fa[x]?x:fa[x]=find(fa[x]);}
void solve(){
	n=read();
	memset(s, 0, sizeof s);
	for(int k=1;k<__;k++)fa[k]=k;
	for(int k=1;k<=n;k++) {
		q[k].i=read(),q[k].j=read(),q[k].e=read();
		s[++s[0]]=q[k].i,s[++s[0]]=q[k].j;
	}
	sort(s+1,s+s[0]);
	map<int,int> m;
	for(int k=1;k<=s[0];k++)
		m.insert(pair<int,int>(s[k], k));//s[k]与k的位置不能搞反,才能通过s[k]检索k
	for(int k=1;k<=n;k++)if(q[k].e) {
		int a=find(m[q[k].i]),b=find(m[q[k].j]);
		if(a!=b)fa[a]=b;
	}
	for(int k=1;k<=n;k++)if(!q[k].e) {
		int a=find(m[q[k].i]),b=find(m[q[k].j]);
		if(a==b) {puts("NO");return;}
	}
	puts("YES");
}
int main() {
	int t=read();
	while(t--)solve();
	return 0;
}
