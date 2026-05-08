#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn = 500005;
const int maxm = 10005;
int n,m,q,l,r,x,cnt,ans,rt[maxn],son[2][maxn*20],sum[maxn*20];
void Insert(int rl,int rn,int l,int r,int v)
{
    sum[rn]=sum[rl]+1;
    if(l==r)return;
    int mid = (l+r)/2;
    if(mid>=v) son[1][rn]=son[1][rl],son[0][rn]=++cnt,Insert(son[0][rl],son[0][rn],l,mid,v);
    else son[0][rn]=son[0][rl],son[1][rn]=++cnt,Insert(son[1][rl],son[1][rn],mid+1,r,v);
    //cout<<rl<<' '<<rn<<' '<<sum[son[0][rn]]<<' '<<sum[son[0][rl]]<<' '<<v<<endl;
}
int query(int rl,int rn,int l,int r,int k)
{
    if(l==r)return l;
    int mid = (l+r)/2;
    if(sum[son[0][rn]]-sum[son[0][rl]]>k) return query(son[0][rl],son[0][rn],l,mid,k);
    if(sum[son[1][rn]]-sum[son[1][rl]]>k) return query(son[1][rl],son[1][rn],mid+1,r,k);
    return 0;
}
int main(void)
{
    //freopen("patuljci10.in","r",stdin);
    //freopen("patuljci.ans","w",stdout);
    scanf("%d%d",&n,&m);
    for(int i = 1; i <= n; i++)rt[i]=++cnt;
    for(int i = 1; i <= n; i++)
    {
        scanf("%d",&x);
        Insert(rt[i-1],rt[i],1,m,x);
    }
    scanf("%d",&q);
    for(int i = 1; i <= q; i++)
    {
        scanf("%d%d",&l,&r);
        ans=query(rt[l-1],rt[r],1,m,(r-l+1)/2);
        if(ans)printf("yes %d\n",ans);
        else printf("no\n");
    }
    return 0;
}
