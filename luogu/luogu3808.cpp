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
int n,cnt;string s;
struct trie{
	int vis[26],fail,num;
}t[1000005];
void build_trie(string s){
	int le=s.length(),p=0;
	rep(i,0,le-1){
		if(!t[p].vis[s[i]-'a'])
			t[p].vis[s[i]-'a']=++cnt;
		p=t[p].vis[s[i]-'a'];
	}
	t[p].num++;//!!!因为匹配串可能有重复，所以要记录有几个这样的串 
}
void init_fail(){
	queue<int> q;
	rep(i,0,25){//第二层的fail指针提前处理为0  
		if(t[0].vis[i]){
			t[t[0].vis[i]].fail=0;
			q.push(t[0].vis[i]);
		}
	}
	while(!q.empty()){
		int fr=q.front();q.pop();
		rep(i,0,25){
			if(t[fr].vis[i]){
				t[t[fr].vis[i]].fail=t[t[fr].fail].vis[i];
				q.push(t[fr].vis[i]);
			}
			else t[fr].vis[i]=t[t[fr].fail].vis[i];
		}
	}
}
int ac_(string s){
	int l=s.length(),p=0,ans=0;
	rep(i,0,l-1){
		p=t[p].vis[s[i]-'a'];
		for(int j=p;j&&t[j].num!=-1;j=t[j].fail){
			ans+=t[j].num;t[j].num=-1;
		}
	}
	return ans;
}
int main(){
	n=read();
	rep(i,1,n){
		cin>>s;
		build_trie(s);
	}
	t[0].fail=0;
	init_fail(); 
	cin>>s;
	printf("%d\n", ac_(s));
	return 0;
}
