#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct heap{
	int val,pre,nxt,id,cnt;
	inline bool operator > (const heap &B) const {return val>B.val;} 
}a[200005],tp;
#include<queue>
priority_queue<heap,vector<heap>,greater<heap> > q;
int n,K,tot;
bool vis[200005];
long long ans;
int main(){
	tot=n=read()-1,K=read();
	int lst=read(),x,pre,nxt;
	for(int i=1;i<=n;i++){
		x=read(),a[i].val=x-lst;
		a[i].id=i,a[i].cnt=1;
		a[i].pre=(i==1)?0:i-1;
		a[i].nxt=(i==n)?0:i+1;
		q.push(a[i]),lst=x;
	}
	a[0]=(heap){0x3f3f3f3f,0,0,0,0};
	while(K){
		tp=q.top(),x=tp.id;q.pop();
		if(vis[x])continue;pre=a[x].pre,nxt=a[x].nxt;
		vis[x]=vis[pre]=vis[nxt]=1;
		ans+=a[x].val,K-=a[x].cnt;
		a[++tot]=(heap){0,a[pre].pre,a[nxt].nxt,tot,0};
		a[tot].val=a[pre].val+a[nxt].val-a[x].val;
		a[tot].cnt=a[pre].cnt+a[nxt].cnt-a[x].cnt;
		q.push(a[tot]);
		a[a[pre].pre].nxt=a[a[nxt].nxt].pre=tot;
	}
	printf("%lld\n", ans);
	return 0;
}
