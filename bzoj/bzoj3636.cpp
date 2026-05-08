#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,L,m,sum[100005],ans[100005];
struct query{
	int id,l,r;
	query(int _id=0,int _l=0,int _r=0):id(_id),l(_l),r(_r) {}
};
typedef vector<query> v;v V;
int f[100005];
void cdq(v id,int l,int r){
	if(r-l+1<L)return;
//	for(int i=0;i<id.size();i++)cout<<id[i].id<<" ";cout<<endl;
	v ls,rs;int mid=(l+r)>>1;
	for(int i=max(l,mid-L+1);i<=mid;i++){
		f[i]=f[i-1]=0;
		for(int j=i-1;j>=l;j--){
			if(j+L-1>=i)f[j]=0;else
			f[j]=max(f[j+1],f[j+L]+sum[j+L-1]);
		}
		for(int j=i;j<=r;j++){
			if(j-L+1<i)f[j]=0;else
			f[j]=max(f[j-1],f[j-L]+sum[j]);
		}
		for(int j=0;j<(signed)id.size();j++)if(id[j].l<=i&&id[j].r>=i)
			ans[id[j].id]=max(ans[id[j].id],f[id[j].l]+f[id[j].r]);
	}
//	cout<<id.size()<<" "<<mid<<" ×ªÒÆ-> "<<endl;
	for(int j=0;j<(signed)id.size();j++){
	//	cout<<"	"<<id[j].id<<" "<<id[j].l<<" "<<id[j].r<<endl;
		if(id[j].r<mid)ls.push_back(id[j]);else
		if(id[j].l>mid)rs.push_back(id[j]);else
		if(id[j].l!=l||id[j].r!=r){
			ls.push_back(query(id[j].id,id[j].l,mid));
			rs.push_back(query(id[j].id,mid+1,id[j].r));
		}
	}
//	cout<<"finished "<<ls.size()<<" "<<rs.size()<<endl;
	cdq(ls,l,mid),cdq(rs,mid+1,r);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),L=read();
	for(int i=1;i<=n;i++)sum[i]=sum[i-1]+read();
	for(int i=n;i>L;i--)sum[i]-=sum[i-L];
	m=read();
	for(int i=1,l,r;i<=m;i++)
		l=read(),r=read(),V.push_back(query(i,l,r));
	cdq(V,1,n);//cout<<endl;
	for(int i=1;i<=m;i++)printf("%d\n", ans[i]);
	return 0;
}
