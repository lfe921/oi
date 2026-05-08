#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline ll read(){ll x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxx 200005
using namespace std;
fastread
struct naive{int v,p;}tmp[maxx];
bool operator < (const naive &a,const naive &b){return a.v<b.v;}
int n,m,info,a[maxx],c[maxx],leave,en/*插入的权值数*/,en2/*离散化之后的权值种类数*/,ma[maxx];
int num[maxx],l[460],chn[12],r[460],maxxum,sumv[460],sum,sz,b[maxx],all;
bool delta[maxx];char op[maxx];
void makeblock(){
    sz=sqrt(en2);if(!sz)sz=1;
    for(sum=1;sum*sz<en2;sum++){
        l[sum]=r[sum-1]+1;
        r[sum]=sum*sz;
        for(int i=l[sum];i<=r[sum];i++) num[i]=sum;
    }
    l[sum]=r[sum-1]+1;
    r[sum]=en2;
    for(int i=l[sum];i<=r[sum];i++) num[i]=sum;
}
void pushdown(const int &p){
    if(delta[p]){
        for(int i=l[p];i<=r[p];i++){
        	b[i]=0;
        }
        delta[p]=0;
    }
}
inline void Insert(const int &x){
    pushdown(num[x]);
    b[x]++;
    sumv[num[x]]++;
    all++;
}
inline void Delete(const int &v){//删除小于等于v的所有权值 
    int used=all;pushdown(num[v]);
    for(int i=v;i>=l[num[v]];i--){
        sumv[num[i]]-=b[i];
        all-=b[i];
        b[i]=0;
    }
    for(int i=num[v]-1;i>=1;i--){
        if(sumv[i]){
    		delta[i]=1;
        	all-=sumv[i];
        	sumv[i]=0;
     	}
    }
    leave+=(used-all);
}
inline int kth(const int &x){
    int cnt=0;
    for(int i=sum;;i--){
        cnt+=sumv[i];
        if(cnt>=x){
            cnt-=sumv[i];
            for(int j=r[i];;j--){
                cnt+=b[j];
                if(cnt>=x){
                    return j;
                }
            }
        }
    }
}
int main(){
	freopen("test.txt","r",stdin);
    scanf("%d%d", &n, &m),op[1]=getchar();op[1]=getchar();
    for(int i=1;i<=n;i++){
    	op[i]=getchar();//op[i]=getchar();
        scanf("%d",&a[i]);op[0]=getchar();op[0]=getchar();
        if(op[i]=='I'){
            tmp[++en].v=a[i]-info;//为新员工消除之前工资变化的影响 
            tmp[en].p=en;
        }
        else if(op[i]=='A') info+=a[i];
        else if(op[i]=='S'){
            info-=a[i];
            tmp[++en].v=m-info-1;//每次删除<=m-info-1的权值 
            tmp[en].p=en;
        }
    }
    sort(tmp+1,tmp+en+1);
    ma[c[tmp[1].p]=++en2]=tmp[1].v;
    for(int i=2;i<=en;i++){
        if(tmp[i].v!=tmp[i-1].v) en2++;
        ma[c[tmp[i].p]=en2]=tmp[i].v;
    } 
    info=en=0;
    makeblock();
    for(int i=1;i<=n;i++){
        if(op[i]=='I'){en++;if(a[i]>=m) Insert(c[en]);}
        else if(op[i]=='A') info+=a[i];
        else if(op[i]=='S'){
            info-=a[i];
            Delete(c[++en]);
        }
        else if(op[i]=='F'){
            if(a[i]>all) puts("-1");
            else printf("%d\n",ma[kth(a[i])]+info);
        }
    }
    printf("%d",leave);
    return 0;
}
/*#include<bits/stdc++.h>
#define lid id<<1
#define rid lid|1
#define mid ((l+r)>>1)
#define L -200005
#define R 200000
int flag[1600005],n,p,ans,tot,min,s,t,f[1600005],k;
char c[3];
void modify(int l,int r,int id) {
	f[id]++;
	if(l==r)return;
	if(flag[id]) 
		flag[lid]=flag[rid]=1,
		flag[id]=0,f[lid]=f[rid]=0;
	if(s<=mid)modify(l,mid,lid);
	else modify(mid+1,r,rid);
}
void modify1(int l,int r,int id) {
	if(s<=l&&r<=t) {
		ans+=f[id],f[id]=0;
		flag[id]=1;  return;
	}
	if(flag[id]) 
		flag[lid]=flag[rid]=1,
		flag[id]=0,f[lid]=f[rid]=0;
	if(s<=mid)modify1(l,mid,lid);
	if(t>mid)modify1(mid+1,r,rid);
	f[id]=f[lid]+f[rid];
}
int query(int l,int r,int id) {
	if(f[id]<k)return -1;
	if(l==r)return l+p;
	if(flag[id]) 
		flag[lid]=flag[rid]=1,
		flag[id]=0,f[lid]=f[rid]=0;
	if(k<=f[rid])return query(mid+1,r,rid);
	k-=f[rid];
	return query(l,mid,lid);
}
int main() {
	scanf("%d%d",&n,&min);
	for(int i=1; i<=n; i++) {
		scanf("%s%d",c,&k);
		if(c[0]=='I'&&k>=min)s=k-p,modify(L,R,1);
		else if(c[0]=='A')p+=k;
		else if(c[0]=='S')p-=k,s=L,t=min-p-1,modify1(L,R,1);
		else if(c[0]=='F')printf("%d\n",query(L,R,1));
	}
	return printf("%d\n",ans),0;
}*/
