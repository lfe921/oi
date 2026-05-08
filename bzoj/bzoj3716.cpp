//https://blog.csdn.net/WerKeyTom_FTD/article/details/79705688
//https://blog.csdn.net/CreationAugust/article/details/50985174
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m;ll w,h,ans;
struct node{
	ll x,y,v;bool soldier;
	bool operator < (const node &B) const {return y<B.y;}
}a[400005];
bool cmp(node A,node B){return A.x<B.x;}
multiset<node> s;
multiset<node>::iterator it,itt;
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),w=read(),h=read();ll x,y;
	for(int i=1;i<=n;i++){
		x=(ll)read()*h,y=(ll)read()*w,a[i].v=read();
		a[i].x=x+y,a[i].y=x-y,a[i].soldier=0,ans+=a[i].v;
	}
	for(int i=1;i<=m;i++){
		x=(ll)read()*h,y=(ll)read()*w,a[i+n].v=read();
		a[i+n].x=x+y,a[i+n].y=x-y,a[i+n].soldier=1;
	}
	sort(a+1,a+1+n+m,cmp);
	for(int i=1;i<=n+m;i++){
		if(!a[i].soldier)s.insert(a[i]);
		else {
			it=s.lower_bound(a[i]);
			while(it!=s.end()&&a[i].v){
				itt=it;itt++;
				if(a[i].v<(*it).v){
					node tmp=(*it);
					tmp.v-=a[i].v;ans-=a[i].v;
					s.erase(it);s.insert(tmp);
					break;
				}
				a[i].v-=(*it).v;
				ans-=(*it).v;
				s.erase(it);
				it=itt;
			}
		}
	}
	printf("%lld\n", ans);
	return 0;
}
