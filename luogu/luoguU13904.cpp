#include<bits/stdc++.h>
#define maxn 800005
#define ll long long
#define rep(i,a,b) for(ll i=a;i<=b;i++)
#define dep(i,a,b) for(ll i=a;i>=b;i--)
#define exit return printf("Error\n"),0;
using namespace std;
char a[180000],c[30000];int b[30000];
int tot=0,tot2=0,tot3=0;
int length(int x) {
	int num=0;
	while(x)x/=10,num++;
	return num;
}
int main() {
	scanf("%s", a+1);
	int l=strlen(a+1);
	if(l%8)exit
		rep(i,1,l)if(a[i]!='0'&&a[i]!='1')exit;
	int i=1;
	do {
		if(a[i]=='1') {
			if(a[i+1]=='1'&&a[i+2]=='1')
				c[++tot]=' ';
			else if(a[i+1]=='0'&&a[i+2]=='1') {
				int tmp=0;
				dep(j,4,0) {
					tmp+=(a[i+7-j]-'0')*(1<<j);
				}
				if(tmp>=26)exit
				else c[++tot]='A'+tmp;
			} else exit;
			i+=8;
		} else {
			int tmp1=0,tmp2=0;
			dep(j,6,0)tmp1+=(a[i+7-j]-'0')*(1<<j);
			i+=8;
			dep(j,7,0)tmp2+=(a[i+8-j]-'0')*(1<<j);
			tmp1/=2,tmp2/=2;
			tmp1+=tmp2;
			b[++tot2]=tmp1;
			c[++tot]='@';
			i+=8;
		}
	} while(i<=l);
	rep(j,1,tot){
		if(c[j]=='@')cout<<b[++tot3];
		else cout<<c[j];
	}
	return 0;
}
