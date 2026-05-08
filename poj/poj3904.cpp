#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,pri[1005],pcnt;
ll cnt[10005],ans;
bool op[10005];
void init(int x){
	pcnt=0;bool op=0;int num=1;
	for(int i=2;i<=sqrt(x*1.0);i++)
		if(x%i==0){pri[++pcnt]=i;while(x%i==0)x/=i;}
	if(x!=1)pri[++pcnt]=x;
	for(int i=1;i<(1<<pcnt);i++,num=1,op=0){
		for(int j=0;j<pcnt;j++)
			if(i&(1<<j))num*=pri[j+1],op^=1;
		cnt[num]++,::op[num]=op;
	}
}
ll C4(ll x){
	return x*(x-1)*(x-2)*(x-3)/24;
}
int main(){
//	freopen("test.in","r",stdin);
	for(;scanf("%d", &n)!=EOF;ans=0){
		memset(cnt,0,sizeof(cnt));
		for(int i=1,x;i<=n;i++)
			x=read(),init(x);
		for(int i=0;i<=10000;i++)if(cnt[i]){
		//	cout<<i<<" "<<cnt[i]<<" "<<op[i]<<endl;
			if(op[i])ans+=C4(cnt[i]);
			else ans-=C4(cnt[i]);
		}
		printf("%lld\n", C4(n)-ans);
	}
	return 0;
}
