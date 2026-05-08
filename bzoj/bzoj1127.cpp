//https://blog.csdn.net/PoPoQQQ/article/details/44625423
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int k,n,a,len[2005][2005],stk[2005],top;
ll s[2005][2005],tmp;int l[2005],r[2005];
ll S(int xl,int yl,int xr,int yr){
	return s[xr][yr]-s[xr][yl-1]-s[xl-1][yr]+s[xl-1][yl-1];
}
int main(){
	k=read(),n=read();
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++){
			a=read(),len[i][j]=a>(k<<1)?0:len[i-1][j]+1;
			if(a>=k&&a<=(k<<1))
				return printf("%d %d %d %d\n", j, i, j, i),0;
			s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+a;
		}
	for(int i=1,j;i<=n;i++){
	//	for(j=1;j<=n;j++)cout<<len[i][j]<<" ";cout<<endl;
		for(top=0,j=1;j<=n+1;stk[++top]=j++)
			for(;top&&len[i][stk[top]]>len[i][j];top--)r[stk[top]]=j-1;
		for(top=0,j=n;j>=0;stk[++top]=j--)
			for(;top&&len[i][stk[top]]>len[i][j];top--)l[stk[top]]=j+1;
	//	cout<<"l: ";for(j=1;j<=n;j++)cout<<l[j]<<" ";cout<<endl;
	//	cout<<"r: ";for(j=1;j<=n;j++)cout<<r[j]<<" ";cout<<endl;
		for(j=1;j<=n;j++)if(len[i][j]){
			if(S(i-len[i][j]+1,l[j],i,r[j])>=k){
				int xl=i-len[i][j]+1,yl=l[j],xr=i,yr=r[j];
			//	cout<<"  "<<xl<<" "<<yl<<" "<<xr<<" "<<yr<<endl;
				while(S(xl,yl,xr,yr)>(k<<1))
					xl==xr?yr--:S(xl+1,yl,xr,yr)>=k?xl++:xr--;
				printf("%d %d %d %d\n", yl, xl, yr, xr);
				return 0;
			}
		}
	}
	puts("NIE");
	return 0;
}
