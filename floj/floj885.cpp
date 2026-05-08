#include<bits/stdc++.h>
#define db double
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace fushu{
#define comp Complex
	struct Complex{
		db a,b;
		comp(db A=0,db B=0):a(A),b(B) {}
		comp operator + (const comp &B) const {return comp(a+B.a,b+B.b);}
		comp operator - (const comp &B) const {return comp(a-B.a,b-B.b);}
		comp operator * (const comp &B) const {return comp(a*B.a-b*B.b,a*B.b+b*B.a);}
	};
}
using namespace fushu;
namespace FFT{
	int nn=1,rev[10000005];
	const db pi=acos(-1);
	void dft(comp *a,int flag){
		for(int i=0;i<nn;i++)
			if(i<rev[i])swap(a[i],a[rev[i]]);
		for(int len=2,mid;len<=nn;len<<=1){
			mid=len>>1;
			comp spin=comp(cos(2*pi/len),flag*sin(2*pi/len));
			for(int j=0;j<nn;j+=len){
				comp now=comp(1,0),tmp;
				for(int k=j;k<j+mid;k++){
					tmp=now*a[k+mid];
					a[k+mid]=a[k]-tmp;
					a[k]=a[k]+tmp;
					now=now*spin;
				}
			}
		}
		if(flag==-1)for(int i=0;i<nn;i++)a[i].a/=nn;
	}
}
using namespace FFT;
int n,m,a[1000005],b[1000005],top;
int vis[1000005],use[1000005];
comp Use[2000005];
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read(),vis[a[i]]=1;
	for(int i=0;i<=m;i++)Use[i]=comp(vis[i],0);
	int k=0;for(int mx=m<<1;nn<=mx;nn<<=1)k++;
	for(int i=0;i<=nn;i++)rev[i]=(rev[i>>1]>>1)|((i&1)<<(k-1));
	dft(Use,1);
//	cout<<"pause"<<endl;
	for(int i=0;i<nn;i++)Use[i]=Use[i]*Use[i];
	dft(Use,-1);
	for(int i=1;i<=m;i++)use[i]=(int)(Use[i].a+0.5);
//	for(int i=1;i<=m;i++)cout<<use[i]<<" ";cout<<endl;
//	for(int i=1;i<=n;i++)
//		for(int j=i;j<=n;j++)
//			if(a[i]+a[j]<=m)use[a[i]+a[j]]=1;
	for(int i=1;i<=m;i++){
		if(!use[i]){if(vis[i])b[++top]=i;}
		else if(!vis[i])return puts("NO"),0;
	}
	printf("YES\n%d\n",top);
	for(int i=1;i<=top;i++)printf("%d ", b[i]);
	return 0;
}
