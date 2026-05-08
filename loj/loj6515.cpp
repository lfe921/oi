#include<bits/stdc++.h>
#define ll long long
#define inf 1000000000000000000LL
using namespace std;
inline void read(int &x) {
	x=0;char ch=getchar();for(;ch<48||ch>57;ch=getchar());
	for(;ch>47&&ch<58;ch=getchar())x=(x<<1)+(x<<3)+ch-'0';
}
int n,mod,tp1,tp2;
inline void updmx(ll &x,ll y){x=x>y?x:y;}
inline int Mod(int x,int y){x+=y;return x<mod?x:x-mod;}
char _s[5];
struct dp{
	ll f[505];
	dp() {memset(f,-0x3f,sizeof(f)),f[0]=0;}
	inline ll &operator [] (int p) {return f[p];}
	void add(dp g,int w,int v) {
		(*this)=g;for(int i=0;i<mod;i++)
			updmx(f[Mod(i,w)],g.f[i]+v);
	}
}s1[50005],s2[50005];
int w1[50005],v1[50005],w2[50005],v2[50005];
int t1[50005],t2[50005],top;
void print(){
	cout<<"--------BEGIN--------"<<endl;
	cout<<tp1<<": ";for(int i=1;i<=tp1;i++)printf("(%d,%d) ", w1[i], v1[i]);putchar('\n');
	cout<<tp2<<": ";for(int i=1;i<=tp2;i++)printf("(%d,%d) ", w2[i], v2[i]);putchar('\n');
	cout<<"--------END--------\n"<<endl;
}
void rebuild(){
	if(tp1){
		top=tp1,tp1=0;for(int i=1;i<=top;i++)t1[i]=w1[i],t2[i]=v1[i];
		for(int i=top>>1;i>=1;i--)
			w2[++tp2]=t1[i],v2[tp2]=t2[i],s2[tp2].add(s2[tp2-1],w2[tp2],v2[tp2]);
		for(int i=(top>>1)+1;i<=top;i++)
			w1[++tp1]=t1[i],v1[tp1]=t2[i],s1[tp1].add(s1[tp1-1],w1[tp1],v1[tp1]);
	}
	else {
		top=tp2,tp2=0;for(int i=1;i<=top;i++)t1[i]=w2[i],t2[i]=v2[i];
		for(int i=top>>1;i>=1;i--)
			w1[++tp1]=t1[i],v1[tp1]=t2[i],s1[tp1].add(s1[tp1-1],w1[tp1],v1[tp1]);
		for(int i=(top>>1)+1;i<=top;i++)
			w2[++tp2]=t1[i],v2[tp2]=t2[i],s2[tp2].add(s2[tp2-1],w2[tp2],v2[tp2]);
	}
}
ll mx1[505],mx2[505];
ll val(int l,int r,int len){
	ll mx=max(mx1[r],mx2[l]);
	return (l>r&&l<(mod/len)*len)?max(mx,mx2[(mod/len)*len]):mx;
}
ll query(int l,int r){
	int len=r-l+1,i,L,R;ll t,ans=-1;
	for(i=0,t=-inf;i<mod;i++){
		if(i%len==len-1)t=s1[tp1][i];
		else updmx(t,s1[tp1][i]);mx1[i]=t;
	}
	for(i=mod-1,t=-inf;i>=0;i--){
		if(i%len==len-1)t=s1[tp1][i];
		else updmx(t,s1[tp1][i]);mx2[i]=t;
	}
	for(i=0;i<mod;i++){
		L=l-i;L=L<0?L+mod:L;R=r-i;R=R<0?R+mod:R;
		updmx(ans,s2[tp2][i]+val(L,R,len));
	}
	return ans;
}
int main(){
	int TI;read(TI);read(n),read(mod);
	for(int i=1,x,y;i<=n;i++){
		scanf("%s", _s);
		if(_s[0]=='I'){
			if(_s[1]=='F'){
				read(w1[++tp1]),w1[tp1]%=mod,read(v1[tp1]);
				s1[tp1].add(s1[tp1-1],w1[tp1],v1[tp1]);
			}
			else{
				read(w2[++tp2]),w2[tp2]%=mod,read(v2[tp2]);
				s2[tp2].add(s2[tp2-1],w2[tp2],v2[tp2]);
			}
		}
		else if(_s[0]=='D'){
			if(_s[1]=='F')
				{if(!tp1){rebuild();if(!tp1)tp2--;else tp1--;}else if(!(--tp1))rebuild();}
			else
				{if(!tp2){rebuild();if(!tp2)tp1--;else tp2--;}else if(!(--tp2))rebuild();}
		}
		else {
			read(x),read(y),printf("%lld\n", query(x,y));
		}
	}
	return 0;
}
