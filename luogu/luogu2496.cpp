#include<cstdio>
#include<cmath>
#include<cstring>
#include<algorithm>
#define INF 1e18
#define ll long long
#define N 100005
#define M 350
using namespace std;
int n,m,b,belong[N],beg[M],end[M];
ll v[N],maxs[M],maxp[M],sv[M],hv[M],add[M];
ll cal(int x,int y) {
	int bx=belong[x];ll tmp=hv[bx],ans;
	for(int i=beg[bx]+1;i<=x;i++) tmp+=v[i]+add[bx];
	ans=tmp;
	for(int i=x+1;i<=y;i++) {
		tmp+=v[i]+add[bx];
		if(tmp>ans) ans=tmp;
	}
	return ans;
}
void maintain(int x) {
	ll tmp;
	tmp=maxs[x]=hv[x];maxp[x]=beg[x];
	for(int i=beg[x]+1;i<=end[x];i++) {
		tmp+=v[i];
		if(tmp>=maxs[x]) maxs[x]=tmp,maxp[x]=i,sv[x]=INF;
		else sv[x]=min(sv[x],(ll)ceil((long double)(maxs[x]-tmp)/(i-maxp[x])));
	}
}
void cleartag(int x) {
	if(!add[x]) return;
	for(int i=beg[x];i<=end[x];i++) v[i]+=add[x];
	add[x]=0;
}
ll height(int x) {
	int bx=belong[x];ll tmp=hv[bx];
	for(int i=beg[bx]+1;i<=x;i++) tmp+=v[i];
	return tmp;
}
int main() {
	memset(maxs,128,sizeof maxs);
	int op,x,y;ll z;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%lld",&v[i]);
	b=max((int)floor(sqrt(n)),2);
	for(int i=1;i<=n;i++) {
		x=belong[i]=(i-1)/b+1;
		if(i%b==1) hv[x]=v[i],beg[x]=i;
		if(i%b==0) end[x]=i;
	}
	for(int i=n;i;i--) v[i]-=v[i-1];
	int num=belong[n];end[num]=n;
	for(int i=1;i<=num;i++) maintain(i);
	for(int i=1;i<=m;i++) {
		scanf("%d%d%d",&op,&x,&y);
		int bx=belong[x],by=belong[y];
		if(op==1) {	
			if(bx==by) printf("%lld\n",max(cal(x,y)-hv[1],0ll));
			else {
				ll ans=max(cal(x,end[bx]),cal(beg[by],y));
				for(int i=bx+1;i<by;i++) {
					if(maxs[i]>ans) ans=maxs[i];
				}
				printf("%lld\n",max(ans-hv[1],0ll));
			}
		}
		else if(op==2) {
			cleartag(bx);cleartag(by);
			ll hx=height(x),hy=height(y);
			if(x%b==1) hv[bx]=hy;
			if(y%b==1) hv[by]=hx;
			v[x]+=hy-hx;v[y]+=hx-hy;v[x+1]+=hx-hy;v[y+1]+=hy-hx;
			maintain(bx);maintain(by);
		}
		else {
			scanf("%lld",&z);
			if(x%b==1) hv[bx]+=z;
			v[y+1]-=(ll)(y-x+1)*z;
			if(bx==by) {
				for(int i=x;i<=y;i++) v[i]+=z;
				cleartag(bx);maintain(bx);
			}
			else {
				hv[by]+=(ll)(beg[by]-x+1)*z;
				for(int i=x;i<=end[bx];i++) v[i]+=z;cleartag(bx);maintain(bx);
				for(int i=beg[by];i<=y;i++) v[i]+=z;cleartag(by);maintain(by);
				for(int i=bx+1;i<by;i++) {
					hv[i]+=(ll)(beg[i]-x+1)*z;
					add[i]+=z;
					if(add[i]>=sv[i]) cleartag(i),maintain(i);
					else maxs[i]+=(ll)(maxp[i]-x+1)*z;
 				}
			}
		}
	}
	return 0;
}
