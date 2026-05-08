#include<iostream>
#include<cstdlib>
#include<cstdio>
using namespace std;
int f[5001],g[5001];
int len,wei,n,tim[5001],mon[5001],ti[5001],s;
int main (){
    scanf ("%d%d",&n,&s);
    for (int b=1;b<=n;++b)
    {
        scanf("%d%d",&tim[b],&mon[b]);
        tim[b]+=tim[b-1];
        mon[b]+=mon[b-1];
        f[b]=2147483647;
    }
    for (int i=1;i<=n;++i)
        for (int j=1;j<=i;++j)
            f[i]=min(f[i],f[j-1]+s*(mon[n]-mon[j-1])+tim[i]*(mon[i]-mon[j-1]));
    printf ("%d",f[n]);
    return 0;
}
