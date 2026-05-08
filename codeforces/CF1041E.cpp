#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[1005],b[1005],dis[1005],po[1005];
bool use[1005];
int mx1[1005],mx2[1005],ans[1005]; 
int main(){
	n=read(),po[n]=1;
	for(int i=1;i<n;dis[a[i]]++,i++){
		a[i]=read(),b[i]=read();
		if(a[i]>b[i])a[i]^=b[i]^=a[i]^=b[i];
		if(b[i]!=n)return puts("NO"),0;
	}
	for(int i=n-1,pre=n;i;i--)if(dis[i])
		po[i]=po[pre]+dis[i],use[po[i]]=1,pre=i;
	for(int i=n,j=1;i>=1;i--)if(!dis[i]){
		for(;j<=n&&use[j];j++);po[i]=j,use[j]=1;
	}
	for(int i=1;i<=n;i++)ans[po[i]]=i;
	for(int i=1;i<=n;i++)mx1[i]=max(mx1[i-1],ans[i]);
	for(int i=n;i>=1;i--)mx2[i]=max(mx2[i+1],ans[i]);
	for(int i=1;i<n;i++){
		for(int j=1;j<=n;j++)
			if(b[j]==mx1[i]&&a[j]==mx2[i+1]){
				a[j]=b[j]=0;goto find;
			}
		return puts("NO"),0;find:;
	}
	puts("YES");
	for(int i=1;i<n;i++)
		printf("%d %d\n", ans[i], ans[i+1]);
	return 0;
}
