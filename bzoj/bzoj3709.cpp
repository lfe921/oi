#include<bits/stdc++.h>
#define _ 100005
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,n1,n2,x,y;ll z;
struct node{int x,y,id;}a[_],b[_];
bool cmp1(node A,node B){return A.x<B.x;}
bool cmp2(node A,node B){return A.y>B.y;}
int main(){
	n=read(),z=read(),x=read(),y=read();
	for(int i=1;i<=n;i++,i<=n?x=read(),y=read():0)
		x<=y?a[++n1]=(node){x,y,i}:b[++n2]=(node){x,y,i};
	sort(a+1,a+1+n1,cmp1);sort(b+1,b+1+n2,cmp2);//cout<<n1<<" "<<n2<<endl;
//	for(int i=1;i<=n1;i++)cout<<a[i].id<<" "<<a[i].x<<" "<<a[i].y<<endl;
//	for(int i=1;i<=n2;i++)cout<<b[i].id<<" "<<b[i].x<<" "<<b[i].y<<endl;
	for(int i=1;i<=n1;z+=a[i].y-a[i].x,i++)
		if(z<=a[i].x)return puts("NIE"),0;
	for(int i=1;i<=n2;z+=b[i].y-b[i].x,i++)
		if(z<=b[i].x)return puts("NIE"),0;
	puts("TAK");
	for(int i=1;i<=n1;i++)printf("%d ", a[i].id);
	for(int i=1;i<=n2;i++)printf("%d ", b[i].id);
	return puts(""),0;
}
/*
3 5
3 1
4 8
8 3
*/ 
