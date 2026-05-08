#include<bits/stdc++.h>
#define find(i) {printf("! %d\n", i);fflush(stdout);return 0;}
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,lst,now;
int cha(int po){
	printf("? %d\n", po);
	fflush(stdout);
	int x=read();
	printf("? %d\n", po+(n>>1));
	fflush(stdout);
	int y=read();
	return y-x;
}
int main(){
	n=read(),lst=cha(1);
	if(n%4==2)return puts("! -1"),0;
	if(lst==0)find(1);
	for(int l=2,r=n/2,mid;l<=r;){
		mid=(l+r)>>1,now=cha(mid);
		if(now==0)find(mid);
		(now*lst<0)?r=mid-1:l=mid+1;
	}
	return 0;
}
