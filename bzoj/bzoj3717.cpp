#include<bits/stdc++.h>
#define MAXN 16777220
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,nn,a[16777220],b[105];
bool cmp(int A,int B){return A>B;}
int f[16777220],mx[16777220];//f[s]:选s的物品,最少用几个包. 
	//mx[s]:选s的物品,用f[s]个包,最后一个包的最大剩余容量.  
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),nn=1<<n;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=n;i>=1;i--)a[1<<(i-1)]=a[i];
	for(int i=1;i<=m;i++)b[i]=read();
	sort(b+1,b+1+m,cmp);m=n;
	for(int i=1,wei,lft,j;i<nn;i++){//wei:当前考虑到第几位,lft:剩下的子集.  
		for(f[i]=m+1,mx[i]=-1,j=i;j;j-=wei){
			wei=(j&-j),lft=i-wei;
			if(a[wei]<=mx[lft]&&((f[lft]==f[i])?mx[i]<mx[lft]-a[wei]:f[lft]<f[i]))
					f[i]=f[lft],mx[i]=mx[lft]-a[wei];
			else if(((f[lft]+1==f[i])?mx[i]<b[f[lft]+1]-a[wei]:f[lft]+1<f[i])&&b[f[lft]+1]>=a[wei])
				f[i]=f[lft]+1,mx[i]=b[f[lft]+1]-a[wei];
		}
	}
	f[nn-1]<=m?printf("%d\n", f[nn-1]):puts("NIE");
	return 0;
}
