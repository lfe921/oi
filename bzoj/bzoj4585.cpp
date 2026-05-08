#include<bits/stdc++.h>
#define _ 600005
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct zps{
	int ls,rs,dis;long long v;
}s[_];
int n,m,tot,fa[_],len[_],rt[_],son[_],cnt;
long long p[_],sum;
int merge(int x,int y){
	if(!x||!y)return x+y;
	if(s[x].v<s[y].v)x^=y^=x^=y;
	s[x].rs=merge(s[x].rs,y);
	if(s[s[x].ls].dis<s[s[x].rs].dis)s[x].ls^=s[x].rs^=s[x].ls^=s[x].rs;
	if(!s[x].rs)s[x].dis=0;else s[x].dis=s[s[x].rs].dis+1;
	return x;
}
int pop(int x){return merge(s[x].ls,s[x].rs);}
int main(){
	n=read(),m=read();
	for(int i=2;i<=n+m;i++)
		fa[i]=read(),len[i]=read(),sum+=len[i],son[fa[i]]++;
	for(int i=n+m;i>=2;i--){
		long long l=0,r=0;
		if(i<=n){
			for(;--son[i];rt[i]=pop(rt[i]));
			r=s[rt[i]].v,rt[i]=pop(rt[i]);
			l=s[rt[i]].v,rt[i]=pop(rt[i]);
		}
		s[++tot].v=l+len[i],s[++tot].v=r+len[i];
		rt[i]=merge(rt[i],merge(tot,tot-1));
		rt[fa[i]]=merge(rt[fa[i]],rt[i]);
	}
	for(;son[1]--;rt[1]=pop(rt[1]));
	for(;rt[1];rt[1]=pop(rt[1]))p[++cnt]=s[rt[1]].v;
	for(int i=1;i<=cnt;i++)sum-=p[i];
	printf("%lld\n", sum);
	return 0;
}
