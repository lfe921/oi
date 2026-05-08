#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
bool vis[10005];
int n,edge[10005][2],match[10005],hctam[10005];
bool matching(int x){
//	cout<<"  "<<x<<endl;
	rep(i,0,1)if(!vis[edge[x][i]]){
		vis[edge[x][i]]=1;
		if(match[edge[x][i]]==-1||matching(match[edge[x][i]])){
			match[edge[x][i]]=x;
			hctam[x]=edge[x][i];
			return 1;
		}
	}
	return 0;
}
int main(){
	n=read();
	rep(i,0,n-1){
		int x=read();
		edge[i][0]=min((x+i)%n,(n-x+i)%n);
		edge[i][1]=max((x+i)%n,(n-x+i)%n);
	//	cout<<x<<" "<<edge[x][0]<<" "<<edge[x][1]<<endl;
	}
	memset(match,-1,sizeof(match));
	dep(i,n-1,0){
		memset(vis,0,sizeof(vis));
		if(!matching(i)){
		//	cout<<i<<endl;
			return printf("No Answer\n"),0;
		}
	}
	rep(i,0,n-1)printf("%d ", hctam[i]);
	return 0;
}
