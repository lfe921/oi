//无a的限制-->同1101
//有限制-->令f[i]为i的约数和,则将f排序,用树状数组维护sigma(f[i]*u(d/i))的前缀和. 
//每次插入小于当前a的f[i](并嵌套上对于d的循环),然后询问前缀和即可. 
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int prime[10005],pcnt,mu[100005];
bool not_prime[100005];
struct F{
	int f,id;
}f[100005];
bool cmpp(F A,F B){return A.f<B.f;}
void init(){
	mu[1]=1,not_prime[1]=1;
	for(int i=2;i<=100000;i++){
		if(!not_prime[i]){
			prime[++pcnt]=i,mu[i]=-1;
		}
		for(int j=1;j<=pcnt&&(ll)i*(ll)prime[j]<=100000;j++){
		//	if(i==179)cout<<"wxh ak ioi "<<j<<" "<<pcnt<<" "<<i<<" "<<prime[j]<<" "<<i*prime[j]<<endl;
			not_prime[i*prime[j]]=1;
			mu[i*prime[j]]=-mu[i];
			if(!(i%prime[j])){
				mu[i*prime[j]]=0;break;
			}
		}
	//	cout<<"Wxh says you are right on "<<i<<endl;
	}
	for(int i=1;i<=100000;i++)
		for(int j=i;j<=100000;j+=i)f[j].f+=i;
	for(int i=1;i<=100000;i++)f[i].id=i;
    sort(f+1,f+1+100000,cmpp);  
}
struct node{
	int n,m,a,id,ans;
}a[20005];
bool cmp(node A,node B){return A.a<B.a;}
bool cmp_(node A,node B){return A.id<B.id;}
int c[100005];
void mdf(int x,int v){
	for(int i=x;i<=100000;i+=(i&(-i)))c[i]+=v;
}
int ask(int x){
	int ret=0;for(;x;x-=(x&-x))ret+=c[x];return ret;
}
int query(int n,int m){
	int ret=0;if(n>m)n^=m^=n^=m;
	for(int i=1;i<=n;i=min(n/(n/i),m/(m/i))+1){
		ret+=(ask(min(n/(n/i),m/(m/i)))-ask(i-1))*(n/i)*(m/i);
	}
	return ret&2147483647;//取模用int自然溢出.  
}
int main(){
	init();int T=read(),p=1;
	for(int i=1;i<=T;i++)
		a[i].n=read(),a[i].m=read(),a[i].a=read(),a[i].id=i,a[i].ans=0;
	sort(a+1,a+1+T,cmp);
	for(int i=1;i<=T;i++){
		for(;f[p].f<=a[i].a&&p<=100000;p++){
			for(int d=f[p].id;d<=100000;d+=f[p].id)
				mdf(d,f[p].f*mu[d/f[p].id]);
		}
		a[i].ans=query(a[i].n,a[i].m);
	}
	sort(a+1,a+1+T,cmp_);
	for(int i=1;i<=T;i++)printf("%d\n", a[i].ans);
	return 0;
}
