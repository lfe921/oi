//http://www.cnblogs.com/cjyyb/p/9756449.html
#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[1005],l[1005][1005],r[1005][1005];
int main() {
	for(int T=read();T--;puts(a[1]==l[2][n]?"0":"1")){
		n=read();
		for(int i=1;i<=n;i++)
			l[i][i]=r[i][i]=a[i]=read();
		for(int len=2;len<=n;len++){
			for(int L=1,R=L+len-1,x,_l,_r;R<=n;L++,R++){
				x=a[R],_l=l[L][R-1],_r=r[L][R-1];
				if(x==_r)l[L][R]=0;
				else if((x<_l&&x<_r)||(x>_l&&x>_r))l[L][R]=x;
				else if(_r<x&&x<_l)l[L][R]=x-1;else l[L][R]=x+1;
				x=a[L],_l=l[L+1][R],_r=r[L+1][R];
				if(x==_l)r[L][R]=0;
				else if((x<_l&&x<_r)||(x>_l&&x>_r))r[L][R]=x;
				else if(_r<x&&x<_l)r[L][R]=x+1;else r[L][R]=x-1;
			}
		}
	}
	return 0;
}
