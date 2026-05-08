//https://www.cnblogs.com/GXZlegend/p/7659498.html
#include<bits/stdc++.h>
#define ll long long
#define mod 19961993
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll p[60]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,
83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,
181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,};
ll inv[60]={9980997,6653998,11977196,8555140,5444180,1535538,10568114,
14708837,3471651,11701858,17386252,1618540,16066970,2321162,18263100,16948862,
12518538,15380552,10725847,1686929,13399146,17182475,12025297,15924736,13582387,
395287,6395590,15857658,16299242,6359573,3300802,18742940,6702567,10914471,
16210746,11765678,5340151,18247466,7769638,8077107,11932588,6506948,1985748,
6619521,5877135,4413707,9744480,10115270,14597757,16475182,18334191,5011379,
18885205,7555336,621385,11309266,12170137,12006660,18304499,11153142,};
struct seg_tree{
	ll w,v;//区间积,质数出现. 
	seg_tree() {}
	seg_tree(int x) {
		w=x,v=0;
		for(int i=0;i<60;i++)
			if(x%p[i]==0)v|=(1LL<<i);
	} 
	seg_tree operator + (const seg_tree &b)const {
		seg_tree ret;
		ret.w=w*b.w%mod,ret.v=v|b.v;
		return ret;
	}
}s[400000];
void build(int id,int l,int r){
	if(l==r){s[id]=seg_tree(3);return;}
	int mid=(l+r)>>1,lid=id<<1,rid=lid|1;
	build(lid,l,mid),build(rid,mid+1,r);
	s[id]=s[lid]+s[rid];
}
void modify(int id,int l,int r,int po,int v){
	if(l==r){s[id]=seg_tree(v);return;}
	int mid=(l+r)>>1,lid=id<<1,rid=lid|1;
	if(mid>=po)modify(lid,l,mid,po,v);
	else modify(rid,mid+1,r,po,v);
	s[id]=s[lid]+s[rid];
}
seg_tree query(int id,int l,int r,int ql,int qr){
	if(ql==l&&qr==r)return s[id];
	int mid=(l+r)>>1;
	if(mid>=qr)return query(id<<1,l,mid,ql,qr);else
	if(mid<ql)return query(id<<1|1,mid+1,r,ql,qr);else
	return query(id<<1,l,mid,ql,mid)+query(id<<1|1,mid+1,r,mid+1,qr);
}
int main(){
//	freopen("test.in","r",stdin);
	build(1,1,100000);seg_tree ans;
	for(int Q=read(),op,x,y;Q--;){
		op=read(),x=read(),y=read();
		if(op==1)modify(1,1,100000,x,y);
		else {
			ans=query(1,1,100000,x,y);
			for(int i=0;i<60;i++)if(ans.v&(1LL<<i))
				ans.w=ans.w*(p[i]-1)%mod*inv[i]%mod;
			printf("%lld\n", ans.w);
		}
	}
	return 0;
}
