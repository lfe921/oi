#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,id[5][5],S;
int Id(int c1,int c2){return (c1-1)*4+c2-1;}
ll sum[16],ans,ret;
vector<int> v[16];
struct node{
	int c1,w,c2;
	void Read(){
		c1=read(),w=read(),c2=read();
		v[Id(c1,c2)].push_back(w),sum[Id(c1,c2)]+=w;
		v[Id(c2,c1)].push_back(w),sum[Id(c2,c1)]+=w;
	}
}a[105];
int app[5],APP;int num;ll val;
void get(int x,int y){
	if(v[Id(x,y)].empty()){num=0,val=0;return;}
	num=v[Id(x,y)].size(),val=sum[Id(x,y)];
	if(S&id[x][y])num--,val-=v[Id(x,y)][0];
}
int dfs(int x){
	if(app[x]==APP)return 0;
	app[x]=APP,ret+=sum[Id(x,x)];
	int R=0,deg=0;
	for(int i=1;i<=4;i++)if(i!=x){
		get(x,i);if(!val)continue;
		ret+=val,deg+=num,R+=dfs(i);
	}
	return R+((deg&1)?1:0);
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i].Read();
	for(int i=0;i<16;i++)if(!v[i].empty())
		sort(v[i].begin(),v[i].end());
	for(int i=1,tot=0;i<4;i++)
		for(int j=i+1;j<5;tot++,j++)
			id[i][j]=id[j][i]=1<<tot;
	for(S=0;S<(1<<6);S++){
		for(int j=1;j<5;j++){
			APP++,ret=0;if(dfs(j)<=2)
				ans=ans>(ret>>1)?ans:(ret>>1);
		}
	}
	printf("%lld\n", ans);
	return 0;
}
