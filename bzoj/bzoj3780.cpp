#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct big_num{
	int a[7];
	#define mx 1073741823
	#define mxx 1073741824
	big_num() {for(int i=0;i<=6;i++)a[i]=0;}
	big_num operator + (big_num b){
		big_num ret;
		for(int i=0;i<=6;i++)ret.a[i]=a[i]+b.a[i];
		for(int i=0;i<6;i++)if(ret.a[i]>mx)ret.a[i]&=mx,ret.a[i+1]++;
		return ret;
	}
	big_num operator - (big_num b){
		big_num ret;
		for(int i=0;i<=6;i++)ret.a[i]=a[i]-b.a[i];
		for(int i=0;i<6;i++)if(ret.a[i]<0)ret.a[i]+=mxx,ret.a[i+1]--;
		return ret;
	}
	void operator += (big_num b) {(*this)=(*this)+b;}
	void operator -= (big_num b) {(*this)=(*this)-b;}
	void operator ++ (int po=0){a[0]++;for(;a[po]>mx;po++)a[po]&=mx,a[po+1]++;}
	void operator -- (int po=0){a[0]--;for(;a[po]<0;po++)a[po]+=mxx,a[po+1]--;}
	void print(){
		int i;
		for(i=201;i>=0;i--)if(a[i/30]&(1<<(i%30)))break;
		if(i<0)putchar('0');
		for(;i>=0;i--)putchar(a[i/30]&(1<<(i%30))?'1':'0');
		puts("");
	}
}L,R,f[205][2][2];
int m,y,a[205];char ss[205];
big_num solve(){
	scanf("%s", ss+1);for(int i=1;i<=m;i++)a[m-i+1]=ss[i]-'0';
	for(int i=1;i<=m;i++)f[i][0][0]=f[i][0][1]=f[i][1][0]=f[i][1][1]=big_num();
	for(int num=0;num<=1;num++)f[1][num][num>=a[1]]++;
	for(int i=1;i<m;i++){
		for(int j=0;j<=1;j++)for(int k=0;k<=1;k++){
			for(int num=0;num<=1;num++){
				f[i+1][(!j)&&(!num)][!((num==a[i+1])?k:(num<a[i+1]))]+=f[i][j][!k];
			}
		}
	}
	return f[m][y][0];
}
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read(),op,i;T--;){
		m=read(),y=read();L=solve(),R=solve();
		for(op=a[1],i=2;i<=m;i++)op=(!op)&&(!a[i]);
		if(op==y)R++;R-=L;R.print();
	}
	return 0;
}
