#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
int n,m,b[1001];
struct node {
	int x,y,t;
} a[100001];
bool cmp(node& A,node& B) {
	return A.t<B.t;
}
bool check;
void ans(int i) {
	if(check==1)return;
	b[a[i].x]=1;
	b[a[i].y]=1;
	for(int j=1; j<=n; j++)if(b[j]==0)return;
	cout<<a[i].t<<endl;
	check=1;
}
int main() {
	scanf("%d%d", &n, &m);
	for(int i=1; i<=m; i++) {
		scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].t);
	}
	sort(a+1,a+1+m,cmp);
	for(int i=1; i<=m; i++) {
		ans(i);
	}
	if(check==0)cout<<-1<<endl;
	return 0;
}
