//https://blog.csdn.net/l_0_forever_lf/article/details/54405940
//https://blog.csdn.net/todobe/article/details/71057536
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct node{
	int x;ll v;
	bool operator < (const node &b) const {return x>b.x;}
}a[1005];
int n;
ll ins[65],ans;
int main(){
	n=read();
	for(int i=1;i<=n;i++)
		a[i].v=read(),a[i].x=read();
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++){
		for(int k=60;k>=0;k--){
			if(a[i].v>>k){
				if(!ins[k]){ins[k]=a[i].v;break;}
				a[i].v^=ins[k];
			}
		}
		if(a[i].v)ans+=a[i].x;
	}
	printf("%lld\n", ans);
}
