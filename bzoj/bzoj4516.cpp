#include<bits/stdc++.h>
#define ll long long
#define _ 200005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void put(ll x){if(x>=10)put(x/10);putchar(x%10+'0');}
int n,i,x;long long ans;
struct ldy{
	int last,tot;
	int fa[_],len[_];
	map<int,int> ch[_];
	ldy() {last=1,tot=1;}
	long long __(int x){
		return len[x]-len[fa[x]];
	}
	void insert(int x){
		int p=last,np=last=++tot;
		len[np]=len[p]+1;
		while(p&&!ch[p][x])ch[p][x]=np,p=fa[p];
		if(!p)fa[np]=1,ans+=__(np);
		else {
			int q=ch[p][x];
			if(len[q]==len[p]+1)fa[np]=q,ans+=__(np);
			else {
				int nq=++tot;
				len[nq]=len[p]+1;ch[nq]=ch[q];
				fa[nq]=fa[q],ans+=__(nq)-__(q);
				fa[np]=fa[q]=nq,ans+=__(np)+__(q);
				while(ch[p][x]==q)ch[p][x]=nq,p=fa[p];
			}
		}
	}
}ldy;
int main(){
	for(n=read(),i=1;i<=n;i++){
		x=read();ldy.insert(x);put(ans);puts("");
	}
	return 0;
}
