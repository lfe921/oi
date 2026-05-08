#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,cnt,vanilla[100],is[10000005];
char S[10000005],ss[100005][105];
struct trie{
	int vis[4],fail,num;
}t[10000005];
void build_trie(char *s){
	int le=strlen(s),p=0;
	rep(i,0,le-1){
		int tmp=s[i],x=vanilla[tmp];
		if(!t[p].vis[x])t[p].vis[x]=++cnt;
		p=t[p].vis[x];
	}
}
int q[10000005],l,r;
void init_fail(){
	rep(i,0,3){
		if(t[0].vis[i]){
			t[t[0].vis[i]].fail=0;
			q[++r]=t[0].vis[i];
		}
	}
	while(l<r){
		int fr=q[++l];
		rep(i,0,3){
			if(t[fr].vis[i]){
				t[t[fr].vis[i]].fail=t[t[fr].fail].vis[i];
				q[++r]=t[fr].vis[i];
			}
			else t[fr].vis[i]=t[t[fr].fail].vis[i];
		}
	}
}
void ac_(){
	int p=0;
	rep(i,0,n-1){
		int tmp=S[i],x=vanilla[tmp];
		p=t[p].vis[x],is[p]=1;
	}
}
int solve(char *s){
	int len=strlen(s),p=0,dep=0,ans=0;
	rep(i,0,len-1){
		int tmp=s[i],x=vanilla[tmp];
		dep++,p=t[p].vis[x];
		if(is[p])ans=max(ans,dep);
	}
	return ans;
}
int main(){
	n=read(),m=read();scanf("%s", S);
	//cin>>S;
	vanilla['E']=0,vanilla['S']=1;
	vanilla['W']=2,vanilla['N']=3;
	rep(i,1,m){
		scanf("%s", ss[i]);
	//	cin>>ss[i];
		build_trie(ss[i]);
	}
	t[0].fail=0;
	init_fail(); ac_();
	for(int i=r;i>=1;i--)
		is[t[q[i]].fail]|=is[q[i]];
	for(int i=1;i<=m;i++){
		printf("%d\n", solve(ss[i]));
	}
}
/*
7 3
SNNSSNS
NNSS
NNN
WSEE
*/
