#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
    int x=0,fu=0;char ch=getchar();
    for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
    for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
    return fu?-x:x;
}
int n,a[200005],b[200005];
ll lg[200005],dis[200005],ans,tmp;
ll f1[200005][20],f2[200005][20];
//f1[x][i] 表示x遍历子树以后再到x深度为i的祖先的最小值. 
//f2[x][i] 表示x遍历子树以后再到深度为i的祖先的兄弟的最小值. 
int main(){
    n=read();
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=2;i<=n;i++)b[i]=read();
    lg[1]=1;for(int i=2;i<=n;i++)
        lg[i]=lg[i>>1]+1,dis[i]=dis[i>>1]+b[i];
    for(int id=n,lid,rid;id;id--){
        lid=id<<1,rid=lid|1;
        if(lid>n){
            for(int j=0,xd_of_fa,lca;j<=lg[id];j++){//xd_of_fa -> 深度为i的祖先的兄弟. 
                xd_of_fa=(id>>(lg[id]-j))^1,lca=(id>>(lg[id]-j+1));
                f2[id][j]=a[xd_of_fa]*(dis[id]+dis[xd_of_fa]-(dis[lca]<<1));
            }
        }
        else if(rid>n){
            for(int j=0,xd_of_fa,lca;j<=lg[id];j++){
                f2[id][j]=f2[lid][j]+a[lid]*b[lid];
            }
        }
        else {
            for(int j=0,xd_of_fa,lca;j<=lg[id];j++){
                f2[id][j] = min (f2[lid][lg[id]+1]+f2[rid][j]+a[lid]*b[lid]
                                ,f2[rid][lg[id]+1]+f2[lid][j]+a[rid]*b[rid]);
            }
        }
    }
    for(int id=n,lid,rid;id;id--){
        lid=id<<1,rid=lid|1;
        if(lid>n){
            for(int j=0,fa;j<=lg[id];j++){
                fa=id>>(lg[id]-j),f1[id][j]=a[fa]*(dis[id]-dis[fa]);
            }
        }
        else if(rid>n){
            for(int j=0,fa;j<=lg[id];j++){
                f1[id][j]=f1[lid][j]+a[lid]*b[lid];
            }
        }
        else {
            for(int j=0,fa;j<=lg[id];j++){
                f1[id][j] = min (f2[lid][lg[id]+1]+f1[rid][j]+a[lid]*b[lid]
                                ,f2[rid][lg[id]+1]+f1[lid][j]+a[rid]*b[rid]);
            }
        }
    }
    ans=f1[1][0];
    for(int i=2;i<=n;ans=min(ans,tmp),i++){
        tmp=f1[i][lg[i]-1];
        for(int j=i,xd_of_fa,lca;j>1;j>>=1){
            xd_of_fa=j^1,lca=j>>1;
            if(xd_of_fa>n)tmp+=a[lca>>1]*b[lca];else
            tmp+=a[xd_of_fa]*b[xd_of_fa]+f1[xd_of_fa][lg[lca]-1];
        }
    }
    printf("%lld\n", ans);
    return 0;
}
