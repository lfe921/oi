#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
char s[100005];
int sa[100005],height[100005],p1[100005],p2[100005],b[100005],rnk[100005],sig=500,n;
void build_sa(){
	int* x=p1;int* y=p2;
	for(int i=0;i<n;i++)b[x[i]=s[i]]++;
	for(int i=1;i<sig;i++)b[i]+=b[i-1];
	for(int i=n-1;i>=0;i--)sa[--b[x[i]]]=i;
	for(int h=1;h<=n;h<<=1){
		int t=0;
		for(int i=n-h;i<n;i++)y[t++]=i;
		for(int i=0;i<n;i++)if(sa[i]>=h)y[t++]=sa[i]-h;
		for(int i=0;i<sig;i++)b[i]=0;
		for(int i=0;i<n;i++)b[x[y[i]]]++;
		for(int i=1;i<sig;i++)b[i]+=b[i-1];
		for(int i=n-1;i>=0;i--)sa[--b[x[y[i]]]]=y[i];
		swap(x,y);t=1;
		x[sa[0]]=0;
		for(int i=1;i<n;i++)x[sa[i]]=y[sa[i]]==y[sa[i-1]] && y[sa[i]+h]==y[sa[i-1]+h] ? t-1 : t++;
		if(t>=n)break;sig=t;
	}
	for(int i=0;i<n;i++)rnk[sa[i]]=i;//,cout<<sa[i]<<" ";cout<<endl;
	int j=0;
	for(int i=0;i<n;i++)if(rnk[i]){
		if(j)j--;int k=sa[rnk[i]-1];
		while(s[i+j]==s[k+j])j++;
		height[rnk[i]]=j;
	}
}
int K,two[20],lg[100005],f[100005][20],id[100005],m;
ll S[100005];//一个字符串的本质不同子串个数为Σ(n-sa[i]-height[i]) 
int ansl,ansr,tmpl,tmpr;
int lcp(int x,int y){
	if(x==y)return n-x;x=rnk[x],y=rnk[y];if(x>y)x^=y^=x^=y;
	return min(f[x+1][lg[y-x]],f[y-two[lg[y-x]]+1][lg[y-x]]);
}
bool ok(int l,int r){
	int Lcp=min(min(r-l+1,tmpr-tmpl+1),lcp(l,tmpl));
	if(Lcp==r-l+1)return 1;if(Lcp==tmpr-tmpl+1)return 0;
	return s[l+Lcp]<=s[tmpl+Lcp];
}
bool check(){
	int k=0;
	for(int i=n-1,j=n-1;i>=0;i=j,k++){
		for(;j>=0&&ok(j,i);j--);
		if(i==j)return 0;
	}
	return k<=K;
}
int main() {
//	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
	K=read(),scanf("%s", s);
	n=strlen(s),build_sa();
//	cout<<"Ended\n";
	two[0]=1;ll tmp=0;
	for(int i=1;i<=17;i++)two[i]=two[i-1]<<1;
	for(int i=2;i<=100000;i++)lg[i]=lg[i>>1]+1;
	for(int i=0;i<n;i++)f[i][0]=height[i];
	for(int j=1;j<=17;j++)for(int i=0;i<n;i++)
		if(i+two[j-1]<n)f[i][j]=min(f[i][j-1],f[i+two[j-1]][j-1]);
	for(int i=0;i<n;i++){
		S[++m]=(tmp+=n-sa[i]-height[i]),id[m]=i;
	}
//	cout<<m<<": \n";for(int i=1;i<=m;i++)cout<<S[i]<<" ";cout<<endl;
	for(ll l=0,r=S[m],mid;l<=r;){
		mid=(l+r)>>1;
		int po=lower_bound(S+1,S+1+m,mid)-S;
		tmpl=sa[id[po]],tmpr=tmpl+height[id[po]]+(mid-S[po-1]-1);
	//	cout<<"Check_"<<l<<" "<<mid<<"  "<<r<<"-> "<<po<<" "<<tmpl<<" "<<tmpr<<endl;
		check()?ansl=tmpl,ansr=tmpr,r=mid-1:l=mid+1;
	}
	for(int i=ansl;i<=ansr;i++)putchar(s[i]);
	return 0;
}
