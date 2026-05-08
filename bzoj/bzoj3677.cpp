#include<bits/stdc++.h>
#define N 220000
using namespace std;
const int INF=0x3f3f3f3f;
int n,ans;
int fir[N],nes[N<<1],v[N<<1],q[N<<1],tot=1;
int f[N],mx[N],mv[N],cm[N],cv[N];
//when this point isn't the center of blueline (f[i])
//when this point is the center of blueline (mx[i]->first big,cm[i]->second big)
//but mx doesn't the biggest num, but ((biggest num)-(when this point isn't the center of blueline))
//cm for the same reason
//mv:which son can make it to mx when this point is the center of blueline
//cv:which son can make it to cm when this point is the center of blueline
void edge(int x,int y,int z) {
	v[++tot]=y;
	q[tot]=z;
	nes[tot]=fir[x];
	fir[x]=tot;
	return;
}
#define edge(x,y,z) edge(x,y,z),edge(y,x,z)
void update(int c,int x,int v) {
	if(v>mx[c]) {
		cm[c]=mx[c];
		cv[c]=mv[c];
		mx[c]=v;
		mv[c]=x;
	} else if(v>cm[c]) {
		cm[c]=v;
		cv[c]=x;
	}
}
void dfs(int c,int fa) {
	f[c]=0;
	mx[c]=cm[c]=-INF;
	mv[c]=cv[c]=0;
	for(int t=fir[c]; t; t=nes[t]) {
		if(v[t]==fa) continue;
		dfs(v[t],c);
		int tmp=max(f[v[t]],f[v[t]]+mx[v[t]]+q[t]);
		f[c]+=tmp;
//		cout<<c<<"->"<<v[t]<<" "<<tmp<<" "<<-tmp+f[v[t]]+q[t]<<endl;
		update(c,v[t],-tmp+f[v[t]]+q[t]);
//		cout<<mx[c]<<" "<<cm[c]<<" "<<f[c]<<endl;
	}
}
void move_root(int c,int fa) {
	ans=max(ans,f[c]);
	for(int t=fir[c]; t; t=nes[t]) {
		if(v[t]==fa) continue;
		int tmp=max(f[v[t]],f[v[t]]+mx[v[t]]+q[t]);
		//delete the contribution from this son
int cur=max(f[c]-tmp,f[c]-tmp+(v[t]==mv[c] cm[c]:mx[c])+q[t]);
		f[v[t]]+=cur;
		update(v[t],c,-cur-tmp+f[c]+q[t]);
		move_root(v[t],c);
	}
}
int main() {
	scanf("%d",&n);
	for(int i=1,x,y,z; i<n; i++) {
		scanf("%d%d%d",&x,&y,&z);
		edge(x,y,z);
	}
	dfs(1,0);
	move_root(1,0);
	printf("%d\n",ans);
	return 0;
}
