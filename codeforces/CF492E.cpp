#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,dx,dy,x,y,Y[1000005],cnt[1000005],ans,_;
int main(){
	n=read(),m=read(),dx=read(),dy=read();
	for(int i=0;i<n;i++)
		(x+=dx)%=n,(y+=dy)%=n,Y[x]=y;
	for(int i=0;i<m;i++)
		x=read(),y=read(),cnt[(y-Y[x]+n)%n]++;
	for(int i=0;i<n;i++)
		if(ans<cnt[i])ans=cnt[i],_=i;
	printf("0 %d\n", _);
	return 0;
}
