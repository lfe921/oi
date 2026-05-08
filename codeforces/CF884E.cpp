#include<bits/stdc++.h>
#define MP make_pair          
#define fi first
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,ans;
bool s[2][20000];
char S[4200];
namespace dsu{
	int fa[40000],now;
	void reset(){for(int i=now*m;i<now*m+m;i++)fa[i]=i;}
	int Find(int x){return x==fa[x]?x:fa[x]=Find(fa[x]);}
	int find(int x,int id){return id?Find(x+m):Find(x);}
	void out(){for(int k=0;k<m+m;k++)cout<<fa[k]<<" ";cout<<endl;}
}
using namespace dsu;
int link(int x,int p1,int y,int p2){
	x=find(x,p1),y=find(y,p2);if(x==y)return 0;fa[x]=y;return 1;
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++){
		scanf("%s", S),now^=1,reset();
		for(int j=0,tmp;j<(m>>2);j++){
			tmp=(S[j]<='9'?S[j]-'0':S[j]-'A'+10);
			for(int p=3;~p;tmp>>=1,p--)s[now][(j<<2)|p]=tmp&1;
		}
		for(int j=0;j<m;ans+=s[now][j],j++)if(s[now][j]){
			if(i>1&&s[now^1][j])ans-=link(j,now^1,j,now);
			if(j>0&&s[now][j-1])ans-=link(j,now,j-1,now);
		}
	}
	printf("%d\n", ans);
	return 0;
}
