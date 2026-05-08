#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define inf 1000000000
#define pa pair<int,int>
using namespace std;
fastread
int n,m,x,ans=0,a[1001][1001],s[1001],l[1001];
char ch[1];
void work(int tmp[]) {
	int top=0,len=0;
	s[top]=l[top]=0;
	rep(i,1,m){
		if(tmp[i]>=s[top]){
			s[++top]=tmp[i];
			l[top]=1;
		}
		else {
			len=0;
			while(top&&s[top]>tmp[i]){
				len+=l[top];
				ans=max(ans,len*s[top--]);
			}
			s[++top]=tmp[i];
			l[top]=len+1;
		}
	}
	len=0;
	while(top){
		len+=l[top];
		ans=max(ans,len*s[top--]);
	}
}
int main() {
	rd(n),rd(m);
	rep(i,1,n)rep(j,1,m){
		scanf("%s", ch);
		if(ch[0]=='F')a[i][j]=a[i-1][j]+1;//从左边到这里最长的F 
	}
	rep(i,1,n)work(a[i]);
	printf("%d", 3*ans);
	return 0;
}
