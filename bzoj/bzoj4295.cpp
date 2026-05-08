#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;
const int maxn=1000010;
typedef long long ll;
int n,m;
ll ans;
int A[maxn],B[maxn],C[maxn],v[maxn],vis[maxn],s[maxn],s1[maxn],s2[maxn],m1[maxn],m2[maxn],p[maxn];
int memp[maxn<<1],*last=memp+maxn,mn[maxn];
char str[maxn];
inline int abs(int x) {
	return x>0?x:-x;
}
void work(int S) {
	int i,j,L=0,sum=0;
	for(i=S; !vis[i]; i=(i+n)%m,L++)  p[L]=i,v[L]=(str[i]=='W')?1:-1,sum+=v[L],vis[i]=1;
	s2[L]=m2[L]=0;
	for(i=0; i<L; i++) s1[i]=s1[i-1]+v[i],m1[i]=min(m1[i-1],s1[i]);
	for(i=L-1; i>=0; i--)  s2[i]=s2[i+1]+v[i],m2[i]=max(m2[i+1],s2[i]),mn[i]=min(s2[i]+m1[i-1],s2[i]-m2[i+1]);
	if(sum<0) {
		sum=-sum;
		for(i=0; i<L; i++) {
			j=p[i];
			if(A[j]!=-1&&A[j]+mn[i]>0)   B[j]=(A[j]+mn[i]+sum-1)/sum,A[j]-=B[j]*sum;
		}
	}
	for(i=0; i<=L; i++)    last[i]=last[-i]=-2;
	for(i=0; i<L; i++) {
		j=p[i];
		if(last[s1[i-1]]==-2)   last[s1[i-1]]=i-1;
		if(A[j]!=-1&&A[j]+mn[i]<=0&&last[-s2[i]-A[j]]!=-2)
			ans=min(ans,(last[-s2[i]-A[j]]+L-i+(ll)B[j]*L)*n+C[j]);
	}
	for(i=0; i<=L; i++)    last[i]=last[-i]=-2;
	for(i=L-1; i>=0; i--) {
		j=p[i],last[s2[i+1]]=i+1;
		if(A[j]!=-1&&A[j]+mn[i]<=0&&last[s2[i]+A[j]]!=-2)
			ans=min(ans,(last[s2[i]+A[j]]-i-1+(ll)B[j]*L)*n+C[j]);
	}
}
inline int rd() {
	int ret=0,f=1;
	char gc=getchar();
	while(gc<'0'||gc>'9') {
		if(gc=='-')f=-f;
		gc=getchar();
	}
	while(gc>='0'&&gc<='9')ret=ret*10+gc-'0',gc=getchar();
	return ret*f;
}
int main() {
	n=rd();
	int i;
	for(i=0; i<n; i++) A[i]=rd();
	m=rd();
	scanf("%s",str);
	for(i=0; i<m; i++) C[i]=i+1;
	for(i=m; i<n; i++) if(A[i]<A[i%m])  A[i%m]=A[i],C[i%m]=i+1;
	for(i=n; i<m; i++) A[i]=-1;
	ans=1ll<<60;
	for(i=0; i<m; i++) if(!vis[i]) work(i);
	if(ans==(1ll<<60))    printf("-1");
	else    printf("%lld",ans);
	return 0;
}
