#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
inline int read() {
	int x=0,f=1;
	char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,tmp1,tmp2,a[50],b[50],ans;
void dfs(int x,int y,int num,bool flag) {
	int tmp=1;
	while(tmp==x||tmp==y)tmp++;
//	cout<<x<<" "<<y<<endl;
	if(x==y) {
		if(num>=2)dfs(a[num-1],flag?b[num-1]:y,num-1,flag&1);
		return;
	}
	if(num>=2)dfs(a[num-1],tmp,num-1,0);
	printf("move %d from %c to %c\n", num, x-1+'A', y-1+'A');
	a[num]=y;
	ans++;
	if(num>=2)dfs(a[num-1],flag?b[num-1]:y,num-1,flag&1);
}
int main() {
	n=read();
	rep(i,1,3) {
		tmp1=read();
		rep(j,1,tmp1)tmp2=read(),a[tmp2]=i;
	}
	rep(i,1,3) {
		tmp1=read();
		rep(j,1,tmp1)tmp2=read(),b[tmp2]=i;
	}
	dfs(a[n],b[n],n,1);
	//当前处理的前后两个数，从后往前处理到了第几个数，当前改这个是处理到了它还是因为要改别的
	printf("%d\n", ans);
	return 0;
}
