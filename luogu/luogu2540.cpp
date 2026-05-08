#include<bits/stdc++.h>
using namespace std;
int sb[18],js[6],n,ddz,ans,lg;
int cats(){
    int ret=0,a=js[1],b=js[2],c=js[3],d=js[4],kl;
    kl=min(a/2,d),a-=kl*2,d-=kl,ret+=kl;
    kl=min(b/2,d),b-=kl*2,d-=kl,ret+=kl;
    kl=min(a,c),a-=kl,c-=kl,ret+=kl;
    kl=min(b,c),b-=kl,c-=kl,ret+=kl;
    return ret+a+b+c+d;
}
void work(int x,int num){
    if(x==14){ans=min(num+cats(),ans);return;}
    if(!sb[x]){work(x+1,num);return;}
    if(sb[x]==4){
        ++js[4];work(x+1,num);--js[4];
        ++js[3],++js[1];work(x+1,num);--js[3],--js[1];
        js[2]+=2;work(x+1,num);js[2]-=2;
        ++js[2],js[1]+=2;work(x+1,num);--js[2],js[1]-=2;
        js[1]+=4;work(x+1,num);js[1]-=4;
    }
    else if(sb[x]==3){
        ++js[3];work(x+1,num);--js[3];
        ++js[1],++js[2];work(x+1,num);--js[1],--js[2];
        js[1]+=3;work(x+1,num);js[1]-=3;
    }
    else if(sb[x]==2){
        ++js[2];work(x+1,num);--js[2];
        js[1]+=2;work(x+1,num);js[1]-=2;
    }
    else {++js[1];work(x+1,num);--js[1];}
}
void dfs(int x,int num){
    if(num>=ans)return;
    if(x==14){work(1,num);return;}
    int i,cnt,j;
    for(i=x;i<=12;++i){
        cnt=0;
        for(j=i;j<=12;++j){
            if(!sb[j])break;
            --sb[j],++cnt;
            if(cnt>=5)dfs(x+1,num+1);
        }
        while(j>i)--j,++sb[j];
    }
    for(i=x;i<=12;++i){
        cnt=0;
        for(j=i;j<=12;++j){
            if(sb[j]<2)break;
            sb[j]-=2,++cnt;
            if(cnt>=3)dfs(x+1,num+1);
        }
        while(j>i)--j,sb[j]+=2;
    }
    for(i=x;i<=12;++i){
        cnt=0;
        for(j=i;j<=12;++j){
            if(sb[j]<3)break;
            sb[j]-=3,++cnt;
            if(cnt>=2)dfs(x+1,num+1);
        }
        while(j>i)--j,sb[j]+=3;
    }
    dfs(x+1,num);
}
int main(){
    int i,x,y;
    scanf("%d%d",&ddz,&n);
    while(ddz--){
        memset(sb,0,sizeof(sb));
        for(i=1;i<=n;++i){
        	scanf("%d%d",&x,&y);
            if(x==1)++sb[12];
            else if(x==2)++sb[13];
            else if(!x)++sb[0];
            else ++sb[x-2];
        }
        ans=14;
        js[1]+=sb[0],dfs(1,0);
        js[1]-=sb[0];if(sb[0]==2)dfs(1,1);
        printf("%d\n",ans);
    }
    return 0;
}
