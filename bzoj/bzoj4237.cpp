#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,top1,top2;long long ans;
struct point{
	int x,y;
	inline bool operator < (const point &B) const {return y>B.y;}
}rd[200005],p[200005],q1[200005],q2[200005];
inline bool cmp(const point &A,const point &B){return A.x<B.x;}
inline bool Cmp(const point &A,const point &B){return A.y<B.y;}
int B_S(int x){
	int l=1,r=top2,mid,ret=0;
	for(;l<=r;){
		mid=(l+r)>>1;
		if(q2[mid].y<x)r=mid-1;
		else l=mid+1,ret=mid;
	}
	return ret;
}
void cdq(int l,int r){
	if(l>=r)return;int mid=(l+r)>>1;
	cdq(l,mid),cdq(mid+1,r);
	for(int i=l;i<=r;i++)p[i]=rd[i];
	sort(p+l,p+1+mid),top1=0;
	sort(p+1+mid,p+1+r),top2=0;
	q1[0]=(point){n+1,n+1};
//	for(int i=l;i<=r;i++)cout<<p[i].x<<" ";cout<<endl;
//	for(int i=l;i<=r;i++)cout<<p[i].y<<" ";cout<<endl;
	for(int i=l,j=mid+1;i<=mid;i++){
		for(;j<=r&&p[i].y<p[j].y;q2[++top2]=p[j++])
			while(top2&&q2[top2].x>p[j].x)top2--;
		for(;top1&&q1[top1].x<p[i].x;top1--);
		q1[++top1]=p[i];
	//	cout<<"	"<<top1<<" "<<top2<<endl;
		ans+=top2-B_S(q1[top1-1].y);
	}
}
int main(){
//	freopen("data.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++)
		rd[i].x=read(),rd[i].y=read();
	sort(rd+1,rd+1+n,Cmp);
	for(int i=1;i<=n;i++)rd[i].y=i;
	sort(rd+1,rd+1+n,cmp);
	for(int i=1;i<=n;i++)rd[i].x=i;
	cdq(1,n);
	printf("%lld\n", ans);
	return 0;
}
