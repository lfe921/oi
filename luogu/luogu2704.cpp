#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define wxh cout<<"wxh"<<endl;
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,m,zt[105],yuan[105],sum[105],tot,f[105][105][105],ans;
//f(i,j,k) --> 第i行，这一行状态为第j种，上一行为第k种  
char s[20];
int main(){
    n=read(),m=read();
	rep(i,1,n){
    	scanf("%s", s);
    	rep(j,0,m-1)if(s[j]=='H')yuan[i]|=(1<<j);
    //	rep(j,0,m-1)
    //		if(getchar()=='H')yuan[i]|=(1<<j);
    //	getchar();
    //	cout<<yuan[i]<<endl;
	}
    rep(i,0,(1<<m)-1)
        if((i&(i<<1))==0&&(i&(i<<2))==0)zt[++tot]=i;
//	rep(i,1,tot)cout<<zt[i]<<endl;
    rep(i,1,tot){
        int tmp=zt[i];
        while(tmp){
            if(tmp&1)sum[i]++;
            tmp>>=1;
        }
    //	cout<<sum[i]<<endl;
    }
    rep(i,1,tot)if(!(yuan[1]&zt[i]))f[1][i][1]=sum[i];
    rep(i,2,n)rep(j,1,tot)rep(k,1,tot)
        if(!(zt[j]&zt[k])&&!(zt[j]&yuan[i])&&!(zt[k]&yuan[i-1])){
            int maxn=0;
            rep(p,1,tot)if(!(zt[p]&zt[j])&&!(zt[p]&zt[k])&&!(zt[p]&yuan[i-2]))
                maxn=max(maxn,f[i-1][k][p]);
            f[i][j][k]=maxn+sum[j];
		//	cout<<i<<" "<<j<<" "<<k<<" "<<f[i][j][k]<<endl;
        }
    rep(i,1,tot)rep(j,1,tot)ans=max(ans,f[n][i][j]);
    printf("%d\n", ans); 
    return 0;
}
