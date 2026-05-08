#include<bits/stdc++.h>
#define begin int n,cnt=1,d[1000];
#define cut1 if(x<=1)return;
#define cut2 if(d[x]){cnt+=d[x];return;}
#define cut cut1 cut2
#define add int tmp=cnt; cnt+=x/2;
#define go for(int i=1;i<=x/2;i++)dfs(i);
#define tag d[x]=cnt-tmp;
#define init scanf("%d", &n);dfs(n);
#define write printf("%d\n", cnt);
#define search void dfs(int x){cut add go tag}
#define end int main(){init write}
using namespace std;
begin search end
