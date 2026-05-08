#include<bits/stdc++.h>
#define _ 1000005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[_],q[_],l,r,f[_],k;
bool small(int x,int y){
	return f[x]==f[y]?a[x]>a[y]:f[x]<f[y];
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	m=read();
	for(l=r=1;m--;l=r=1){
		k=read(),q[1]=1;
		for(int i=2;i<=n;i++){
			while(l<=r&&q[l]<i-k)l++;
			f[i]=f[q[l]]+(a[q[l]]<=a[i]);
			while(l<=r&&small(i,q[r]))r--;
			q[++r]=i;
		}
		printf("%d\n", f[n]);
	}
	return 0;
}
