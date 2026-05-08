#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
typedef unsigned long long ull;
namespace H{//hash-map
	int head[10233333],nxt[20000010],tot;
	int len[20000010],cnt[20000020];
	ull val[20000010];
	void insert(int Len,ull Val){
		int x=Val%10233333,last=0,i;
		for(i=head[x];i;last=i,i=nxt[i])
			if(len[i]==Len&&val[i]==Val)break;
		if(i)cnt[i]++;
		else {
			(last)?nxt[last]=++tot:head[x]=++tot;
			len[tot]=Len,val[tot]=Val,cnt[tot]=1;
		}
	}
	void erase(int Len,ull Val){
		int x=Val%10233333,i;
		for(i=head[x];i;i=nxt[i])
			if(len[i]==Len&&val[i]==Val)cnt[i]--;
	}
	int find(int Len,ull Val){
		int x=Val%10233333,i;
		for(i=head[x];i;i=nxt[i])
			if(len[i]==Len&&val[i]==Val)return cnt[i];
		return 0;
	}
}
int n,m,a[200005];
ull base[55],Base=233;
int lst[200005],nxt[200005];
char ss[10000005];
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),base[0]=1;
	for(int i=1;i<50;i++)base[i]=base[i-1]*Base;
	for(int i=1;i<=n;i++)a[i]=read(),H::insert(1,a[i]+'0');
	ull t1,t2,ans;for(int op,x,y;m--;){
		op=read();
		if(op==1){
			x=read(),y=read(),nxt[x]=y,lst[y]=x,t1=0;
			for(int i=1,now=x;i<50&&now;now=lst[now],i++){
				t1+=(a[now]+'0')*base[i-1],t2=0;
				for(int j=1,Now=y;i+j<=50&&Now;Now=nxt[Now],j++)
					t2=t2*Base+(a[Now]+'0'),H::insert(i+j,t1*base[j]+t2);
			}
		} else
		if(op==2){
			x=read(),y=nxt[x],nxt[x]=0,lst[y]=0,t1=0;
			for(int i=1,now=x;i<50&&now;now=lst[now],i++){
				t1+=(a[now]+'0')*base[i-1],t2=0;
				for(int j=1,Now=y;i+j<=50&&Now;Now=nxt[Now],j++)
					t2=t2*Base+(a[Now]+'0'),H::erase(i+j,t1*base[j]+t2);
			}
		} else
		/*op==3*/{
			scanf("%s", ss+1),x=read(),y=strlen(ss+1),t1=0,ans=1;
			for(int i=1;i<x;i++) t1=t1*Base+ss[i];
			for(int i=x;i<=y;i++,t1-=ss[i-x]*base[x-1])
				t1=t1*Base+ss[i],ans=ans*(H::find(x,t1))%mod;
			printf("%llu\n", ans);
		}
	}
	return 0;
}
