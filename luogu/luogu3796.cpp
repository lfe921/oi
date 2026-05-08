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
int n,cnt;string s[200];
struct trie{
	int vis[26],fail,num;
}t[1000005];
void reset(int now){
	memset(t[now].vis,0,sizeof(t[now].vis));
    t[now].fail=0;
    t[now].num=0;
}
void build_trie(string s,int bianhao){
	int le=s.length(),p=0;
	rep(i,0,le-1){
		if(!t[p].vis[s[i]-'a']){
			t[p].vis[s[i]-'a']=++cnt;
			reset(cnt);
		}
		p=t[p].vis[s[i]-'a'];
	}
	t[p].num=bianhao;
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
struct ans{
	int id,tot;
}final[200];
void ac_(string s){
	int l=s.length(),p=0;
	rep(i,0,l-1){
		p=t[p].vis[s[i]-'a'];
		for(int j=p;j&&t[j].num!=-1;j=t[j].fail){
			final[t[j].num].tot++;
		}
	}
}
bool cmp(ans A,ans B){
	if(A.tot!=B.tot)return A.tot>B.tot;
	return A.id<B.id;
}
int main(){
	while(~scanf("%d", &n)&&n){
		cnt=0;reset(0);
		rep(i,1,n){
			cin>>s[i];
			final[i].id=i;
			final[i].tot=0;
			build_trie(s[i],i);
		}
		t[0].fail=0;
		init_fail(); 
		cin>>s[0];
		ac_(s[0]);
		sort(final+1,final+1+n,cmp);
	//	rep(i,1,n)cout<<final[i].tot<<" "<<final[i].id<<endl;
		int mx=final[1].tot;
		printf("%d\n", mx);
		rep(i,1,n){
			if(final[i].tot==mx){
				cout<<s[final[i].id]<<endl;
			}
			else break;
		}
	}
	return 0;
}
