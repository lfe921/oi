#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#define wxh cout<<"wxh"<<endl;
using namespace std;
int n,a[30];
char s[4][30];
bool vis[30];
int change(char c) {return c-'A'+1;}
void dfs(int h,int l,int jin) { // 行 // 列 // 进位 //从上到下，从右到左dfs
	if(l==0) { //扫完了
		if(jin==0) {
			//wxh
			for (int i=1; i<n; i++)
				printf("%d ",a[i]);
			printf("%d\n",a[n]);
			exit(0);
		}
		return;
	}
	for(int i=l-1; i>=1; i--) { //剪枝
		int jia1=a[change(s[1][i])];
		int jia2=a[change(s[2][i])];
		int he=a[change(s[3][i])];
		if(jia1==-1||jia2==-1||he==-1) continue;
		if((jia1+jia2)%n!=he&&(jia1+jia2+1)%n!=he) return;
	}
	if(a[change(s[h][l])]==-1) {
		for(int i=n-1;i>=0;i--){//枚举这一位的数 
			if(!vis[i]){
				if(h==3){
					int he=a[change(s[1][l])]+a[change(s[2][l])]+jin;
					if(he%n!=i)continue;
					vis[i]=1;a[change(s[3][l])]=i;//赋值，标记这个数用过 
					dfs(1,l-1,he/n);
					vis[i]=0;a[change(s[3][l])]=-1;//赋值，标记这个数用过 
				}
				else {
					//wxh
					a[change(s[h][l])]=i;vis[i]=1;
					dfs(h+1,l,jin);
					a[change(s[h][l])]=-1;vis[i]=0;
				}
			}
		}
	} else {
		if(h!=3)dfs(h+1,l,jin);
		else {
			int he=a[change(s[1][l])]+a[change(s[2][l])]+jin;
			if(he%n!=a[change(s[3][l])])return;
			dfs(1,l-1,he/n);
		}
	}
}
int main() {
	scanf("%d", &n);
	for(int i=1; i<=3; i++) 
	    scanf("%s",s[i]+1);
	memset(a,-1,sizeof(a));
	dfs(1,n,0);
	return 0;
}
