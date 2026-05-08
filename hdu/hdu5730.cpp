#include<bits/stdc++.h>
#define mod 313
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace FFT{
	const double PI=3.1415926535897932384626;
	#define cp Complex
	struct Complex{//复数结构体. 
		double x,y;//实部和虚部 x + yi . 
		Complex(double xxx=0.0,double yyy=0.0){x=xxx,y=yyy;}
		Complex operator + (const Complex &b) const {return Complex(x+b.x,y+b.y);}
		Complex operator - (const Complex &b) const {return Complex(x-b.x,y-b.y);}
		Complex operator * (const Complex &b) const {return Complex(x*b.x-y*b.y,x*b.y+y*b.x);} 
	};
	//进行FFT和IFFT前的反转变换. 
	//位置i和（i二进制反转后的位置）互换. 
	//len必须去2的幂. 
	void change(cp y[],int len){
		for(int i=1,j=len/2,k;i<len-1;i++){
			if(i<j)swap(y[i],y[j]);
        	//交换护卫小标反转的元素，if(i<j) 保证交换一次
        	//i做正常的+1，j左反转类型的+1，始终保持i和j是反转的
        	k=len/2;
        	while(j>=k)j-=k,k/=2;
        	if(j<k)j+=k;
		}
	}
	//FFT
	//len必须为2 ^ k形式
	//on == 1时是DFT，on == -1时是IDFT
	void fft(cp y[],int len,int dft){
		change(y,len);
		for(int h=2;h<=len;h<<=1){
			cp wn(cos(-dft*2*PI/h),sin(-dft*2*PI/h));
			for(int j=0;j<len;j+=h){
				cp w(1,0);
				for(int k=j;k<j+h/2;k++){
					cp u=y[k];
					cp t=w*y[k+h/2];
					y[k]=u+t;y[k+h/2]=u-t;
					w=w*wn;
				}
			}
		}
		if(dft==-1)for(int i=0;i<len;i++)y[i].x/=len; 
	}
}
using namespace FFT;
cp x[400005],y[400005];
int n,a[400005],dp[400005];
void cdq(int l,int r){
	if(l==r){
		(dp[l]+=a[l])%=mod;return;
	}
	int mid=(l+r)>>1,len=1;
	cdq(l,mid);
	for(;len<=(r-l+1);len<<=1);
	for(int i=0;i<len;i++)x[i]=y[i]=cp(0,0);
	for(int i=l;i<=mid;i++)x[i-l]=cp(dp[i],0);
	for(int i=1;i<=r-l;i++)y[i-1]=cp(a[i],0);
	fft(x,len,1);
	fft(y,len,1);
	for(int i=0;i<len;i++)x[i]=x[i]*y[i];
	fft(x,len,-1);
	for(int i=mid+1;i<=r;i++)
		(dp[i]+=x[i-l-1].x+0.5)%=mod;
	cdq(mid+1,r);
}
int main(){
//	freopen("test.in","r",stdin);
	while(scanf("%d", &n)&&n){
		for(int i=1;i<=n;i++)
			a[i]=read()%mod,dp[i]=0;
		cdq(1,n);printf("%d\n", dp[n]);
	}
	return 0;
}
