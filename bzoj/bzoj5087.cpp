#include<bits/stdc++.h>
#define bit bitset<8005>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct node{
	int len;
	bitset<8005> b;
	void in(){
		len=read();
		for(int i=0,x;i<=len;i++)
			x=read(),x?b[i]=1:0;
	}
}f,g,h,ans;
void multi(bit A,bit B,bit &C,int len){
	C=0;for(int i=0;i<=len;i++)
		if(A[i])C^=(B<<i);
	for(int i=len<<1;i>=len;i--)
		if(C[i])C^=(h.b<<(i-len));
}
int mx[(1<<16)];
bit poww[17],sett[(1<<16)];//poww[i]:g的i次方.
						//sett[S]:选择了S这种集合的g的i次方的积. 
bit tmp,now;
int main(){
	f.in();g.in();h.in();
	for(int i=g.len;i>=h.len;i--)
		if(g.b[i])g.b^=h.b<<(i-h.len);
	poww[0][0]=1;
	for(int i=1;i<=16;i++)multi(poww[i-1],g.b,poww[i],h.len);
	sett[1][0]=1;
	for(int i=2;i<(1<<16);i++){
		mx[i]=mx[i>>1]+1;
		sett[i]=sett[i^(1<<mx[i])]^poww[mx[i]];
	}
	now[0]=1;
	for(int i=0,chose=0;i<=f.len;i+=16,chose=0){
		for(int j=i;j<=i+15;j++)chose|=(f.b[j]<<(j-i));
		multi(sett[chose],now,tmp,h.len);
		ans.b^=tmp;
		multi(now,poww[16],now,h.len);
	}
	for(;!ans.b[h.len]&&h.len!=-1;h.len--);
	if(h.len==-1)return puts("0 0"),0;
	printf("%d ", h.len);
	for(int i=0;i<=h.len;i++)printf("%d ", ans.b[i]?1:0);
	return 0;
}
