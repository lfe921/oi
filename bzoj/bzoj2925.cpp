#include<bits/stdc++.h>
#define ll long long
#define wxh 1000000
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int k,n,f[10][wxh],num[10],mn[wxh],kk;
void modify(int x,int val) {
	mn[val]=x,f[x][++num[x]]=val;
}
int main() {
	k=read(),n=read(),kk=k;
	for(int i=1; i<=8; i++) {
		if(kk<wxh)modify(i,kk);
		for(int j=1; j<i; j++) {
			int jj=i-j;
			for(int i1=1; i1<=num[j]; i1++) {
				for(int i2=1; i2<=num[jj]; i2++) {
					int t1=f[j][i1],t2=f[jj][i2];
					if(t1+t2<wxh&&mn[t1+t2]==0)modify(i,t1+t2);
					if(t1-t2<wxh&&t1-t2>0&&mn[t1-t2]==0)modify(i,t1-t2);
					if(t1<=wxh/t2&&t1*t2<wxh&&mn[t1*t2]==0)modify(i,t1*t2);
					if(t1%t2==0&&t1/t2<wxh&&mn[t1/t2]==0)modify(i,t1/t2);
				}
			}
		}
		(kk*=10)+=k;
	}
	while(n--) {
		k=read();
		mn[k]?printf("%d\n", mn[k]):puts("NIE");
	}
	return 0;
}
