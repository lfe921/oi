#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,cnt[405][405],ans;
struct node{
	int st,ed;
}a[205];
namespace LSH{
	int lsh[405],lxs;
	void Lsh(){
		sort(lsh+1,lsh+1+lxs);
		lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
		for(int i=1;i<=n;i++){
			a[i].st=lower_bound(lsh+1,lsh+1+lxs,a[i].st)-lsh;
			a[i].ed=lower_bound(lsh+1,lsh+1+lxs,a[i].ed)-lsh;
			for(int p=a[i].st;p>=1;p--)
				for(int q=a[i].ed;q<=lxs;q++)cnt[p][q]++;
		}
	}
}
using namespace LSH;
int f1[405][405],f2[405][405],f[405][405];
int calc(int l,int r,int p,int q){
	return min(cnt[l][r]+p+q,f1[l][p]+f2[r][q]);
}
int main() {
//	freopen("data.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++){
		a[i].st=read(),a[i].ed=read();
		a[i].ed+=a[i].st;
		lsh[++lxs]=a[i].st,lsh[++lxs]=a[i].ed;
	}
	Lsh();
	memset(f1,-1,sizeof(f1)),f1[1][0]=0;
	memset(f2,-1,sizeof(f2)),f2[lxs][0]=0;
	for(int r=2;r<=lxs;r++){
		for(int i=cnt[1][r];i>=0;i--){
			for(int l=1;l<=r;l++){
				if(i>=cnt[l][r])f1[r][i]=max(f1[r][i],f1[l][i-cnt[l][r]]);
				if(f1[l][i]!=-1)f1[r][i]=max(f1[r][i],f1[l][i]+cnt[l][r]);
			}
			f1[r][i]=max(f1[r][i],f1[r][i+1]);
		}
	}
	for(int l=lxs-1;l>=1;l--){
		for(int i=cnt[l][lxs];i>=0;i--){
			for(int r=l;r<=lxs;r++){
				if(i>=cnt[l][r])f2[l][i]=max(f2[l][i],f2[r][i-cnt[l][r]]);
				if(f2[r][i]!=-1)f2[l][i]=max(f2[l][i],f2[r][i]+cnt[l][r]);
			}
			f2[l][i]=max(f2[l][i],f2[l][i+1]);
		}
	}
	for(int i=1;i<lxs;i++){
		for(int j=i+1;j<=lxs;j++){
			int q=cnt[j][lxs],t1,t2;
			for(int p=0;p<=cnt[1][i];p++){
				t1=calc(i,j,p,q),t2=calc(i,j,p,q-1);
				for(;q&&t2>=t1;q--,t2=calc(i,j,p,q-1))t1=t2;
				f[i][j]=max(f[i][j],t1);
			}
			ans=max(ans,f[i][j]);
		}
	}
	printf("%d\n", ans);
	for(int i=1,l,r;i<=n;i++){
		for(ans=0,l=a[i].st;l>=1;l--)
			for(r=a[i].ed;r<=lxs;r++)ans=max(ans,f[l][r]);
		printf("%d\n", ans);
	}
	return 0;
}
