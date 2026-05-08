#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n;
struct node{
	int a,b,id;
	inline bool operator < (const node &B) const {return a>B.a;}
}a[100005];
int main(){
	n=read(),printf("%d\n", n/2+1);
	for(int i=1;i<=n;i++)a[i].a=read();
	for(int i=1;i<=n;i++)a[i].b=read();
	for(int i=1;i<=n;i++)a[i].id=i;
	sort(a+1,a+1+n);
	if(n&1){
		printf("%d ", a[1].id);for(int i=2;i<=n;i+=2)
			printf("%d%c", a[i].b>a[i+1].b?a[i].id:a[i+1].id,i==n?'\n':' ');
	}
	else {
		printf("%d ", a[1].id);for(int i=2;i<n;i+=2)
			printf("%d ", a[i].b>a[i+1].b?a[i].id:a[i+1].id);
		printf("%d\n", a[n].id);
	}
	return 0;
}
