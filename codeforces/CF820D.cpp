#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[1000005],cnt[1000005],mnpo;
long long ans,mn,add,del;
inline int abs(int x){return x<0?-x:x;}
void updans(int id){mnpo=mn>ans?id:mnpo,mn=mn>ans?ans:mn;}
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		a[i]=read(),ans+=abs(a[i]-i);
		cnt[(a[i]-i+n)%n]++,a[i]>i?del++:add++;
	}
	mn=ans,mnpo=0;
	for(int i=1;i<n;updans(i),i++){
		ans=ans+(add-1)-del;//-1:最后一位. 
		ans=ans-(n-a[n-i+1])+a[n-i+1]-1;
		add+=cnt[i]-1,del-=cnt[i]-1;//-1:最后一位移动到第一位. 
	}
	printf("%lld %d\n", mn, mnpo);
	return 0;
}
