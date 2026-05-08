//拓扑排序裸题 
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
struct node {
	int ans,cnt;
	int num;//记录比他少的人的个数 
	int date[20];//比他少的人的标号
} a[10001];
int n,m,f,t;
int max(int x,int y){return x>y?x:y;}
//拓扑排序 
bool topsort(int n) {
	int k=0;
	while(k<n) {
		int f=0,t;
		for(int i=1; i<=n; i++) {
			if(a[i].cnt==0) {
				a[i].cnt--;
				k++;
				t=a[i].ans+1;
				for(int j=0; j<a[i].num; j++) {
					a[a[i].date[j]].cnt--;
					a[a[i].date[j]].ans=max(a[a[i].date[j]].ans,t);
				}
				f=1;break;
			}
		}
		if(f==0)return 0;
	}
	return 1;
}
void read() {
	memset(a,0,sizeof(a));
	for(int i=0; i<m; i++) {
		scanf("%d%d",&f,&t);
		a[t].date[a[t].num++]=f;
		a[f].cnt++;
	}
}
void write() {
	if(!topsort(n))printf("-1\n");
	else {
		int ans=0;
		for(int i=1; i<=n; i++)
			ans+=a[i].ans;
		ans+=888*n;
		printf("%d\n", ans);
	}
}
int main() {
	while(scanf("%d%d",&n,&m)!=EOF) {
		read();write();
	}
	return 0;
}
