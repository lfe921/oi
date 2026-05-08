#include<iostream>
#include<cstdio>
#define foor(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
using namespace std;
int n,a[100005],head[100005],vis[100005],tot,fr,to,ans[100005],maxn;
struct edge{int t,next;}e[100005];
void add(int f,int t){e[++tot].next=head[f];e[tot].t=t;head[f]=tot;}
int dfs(int arr){
	vis[arr]=1;
	for(int i=head[arr];i;i=e[i].next)
	if(!vis[e[i].t]){dfs(e[i].t);
	if(dfs(e[i].t)>0)ans[arr]+=ans[e[i].t];}
	return ans[arr];
}
int main(){
	scanf("%d", &n); foor(i,1,n){scanf("%d", &a[i]),ans[i]=a[i];}
	foor(i,1,n-1){scanf("%d%d", &fr, &to);add(fr,to);add(to,fr);}
	dfs(1);foor(i,1,n)maxn=max(maxn,ans[i]);printf("%d\n", maxn);
	return 0;
}
/*60·ÖTLE 
int n,a[100005],head[100005],tot,fr,to;
struct edge{int t,next;}e[100005];
void add(int f,int t){e[++tot].next=head[f];e[tot].t=t;head[f]=tot;}
ll ans=-999999999;
int dfs(int now,int fa){
	ll tmp=a[now];
	for(int i=head[now];i;i=e[i].next)
		if(e[i].t!=fa){dfs(e[i].t,now);
			tmp+=dfs(e[i].t,now)>0?dfs(e[i].t,now):0;
		}
	ans=max(ans,tmp); 
	return tmp;
}
int main(){
	scanf("%d", &n);
	for(int i=1;i<=n;i++)scanf("%d", &a[i]);
	for(int i=1;i<n;i++){
		scanf("%d%d", &fr, &to);
		add(fr,to);add(to,fr);
	}
	dfs(1,0);printf("%lld\n", ans);
	return 0;
} */
