#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
struct Node {
	char s[15];
	int len,top;
} dna[15];
int n,T;
char buf[4]= {'A','C','G','T'};
bool dfs(int l,int limit) {
	int remain=0;
	for(int i=0; i<n; i++) {
		if(dna[i].len-dna[i].top>remain) {
			remain=dna[i].len-dna[i].top;
		}
	}
	if(remain==0)    return true;
	if(remain+l>limit)    return false; //重要剪枝一
	for(int i=0; i<4; i++) {
		bool tag=false;
		int vis[15]= {0};
		for(int j=0; j<n; j++) {
			if(buf[i]==dna[j].s[dna[j].top]) {
				vis[j]=1;
				dna[j].top++;
				tag=true;
			}
		}
		if(!tag)    continue;//重要剪枝二
		if(dfs(l+1,limit)) {
			return true;
		}
		for(int j=0; j<n; j++) {
			if(vis[j]) {
				dna[j].top--;
			}
		}
	}
	return false;
}
int main() {
	scanf("%d",&T);
	while(T--) {
		scanf("%d",&n);
		int limit=0;
		for(int i=0; i<n; i++) {
			scanf("%s",dna[i].s);
			dna[i].len=strlen(dna[i].s);
			dna[i].top=0;
			limit=max(limit,dna[i].len);
		}
		while(!dfs(0,limit)) {
			for(int i=0; i<n; i++) {
				dna[i].top=0;
			}
			limit++;
		}
		printf("%d\n",limit);
	}
	return 0;
}
