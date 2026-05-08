#include<bits/stdc++.h>
using namespace std;
int n,x,y,f[1000005];bool vis[1000005];
int findfa(int x){
	return f[x]==x?x:f[x]=findfa(f[x]);
}
int main(){
	scanf("%d", &n);
	for(int i=1;i<=100000;i++)f[i]=i;
	for(int i=1;i<=n;i++){
		scanf("%d%d", &x, &y);
		int fx=findfa(x),fy=findfa(y);
		//	cout<<fx<<" "<<fy<<endl;
		if(fx==fy)vis[fx]=1;
		else {
			int mx=max(fx,fy),mn=min(fx,fy);
			if(vis[mn])vis[mx]=1;
			else vis[mn]=1;
			f[mn]=mx;
		}
	}
//	for(int i=1;i<=n;i++)cout<<vis[i]<<endl;
	for(int i=1;i<=n+1;i++)if(!vis[i])
		return printf("%d\n", i-1),0;
}
/*
2
1 3
2 4
*/
