/*
f[i]=max{f[j]/(a[j]*rate[j]+b[j])*rate[j]*a[i]+f[j]/(a[j]*rate[j]+b[j])*b[i]}. 
其中，x[j]=f[j]/(a[j]*rate[j]+b[j])*rate[j]表示第j天最多可以拥有的A货币的数量. 
　　　y[j]=f[j]/(a[j]*rate[j]+b[j])表示第j天最多可以拥有的B货币的数量. 
那么方程可化简为f[i]=max{x[j]*a[i]+y[j]*b[i]}，那么我们就是要选择一个最优的决策点(x[j],y[j])来更新f[i]得到最优解. 
变形：y[j]=f[i]/b[i]-x[j]*a[i]/b[i]，这是一个直线的斜截式方程. 
由于我们是用j去更新i，那么就相当于每次用一条斜率为-a[i]/b[i]的直线去切由若干(x[j],y[j])点组成的集合，能得到的最大截距的点，就是最优决策点. 
进一步，就是要维护一个由若干(x[j],y[j])点组成凸壳，因为最优决策点一定在凸壳上. 
但是对于斜率-a[i]/b[i]和点(x[j],y[j])都是无序的，于是我们只能用一棵平衡树来维护凸壳或cdq分治.  
*/
#include<bits/stdc++.h>
#define _ 100005
#define eps 1e-10
using namespace std;
int n,h[_];
double dp[_];
struct node{
	double a,b,x,y,tp2,r;
	int id;
}q[_],fz[_];
bool cmp(node A,node B) {return A.tp2>B.tp2;}
double xielv(int u,int v) {
	if(v==0)return -1e20;else
	if(fabs(q[u].x-q[v].x)<eps)return 1e20;
	return(q[u].y-q[v].y)/(q[u].x-q[v].x);
}
void cdq(int l,int r) {
    if(l==r) {
        dp[l]=max(dp[l],dp[l-1]);
        q[l].y=dp[l]/(q[l].a*q[l].r+q[l].b); q[l].x=q[l].y*q[l].r;
        return;
    }
    int mid=(l+r)>>1,tp1=l,tp2=mid+1;
    for(int i=l; i<=r; i++)
        if(q[i].id<=mid)fz[tp1++]=q[i]; else fz[tp2++]=q[i];
    for(int i=l; i<=r; i++)q[i]=fz[i];
    cdq(l,mid);tp2=0,tp1=1;
    for(int i=l; i<=mid; i++) {
        while(tp2>1&&xielv(h[tp2],i)+eps>xielv(h[tp2-1],h[tp2]))tp2--;
        h[++tp2]=i;
    }
    h[++tp2]=0;
    for(int i=mid+1; i<=r; i++) {
        while(tp1<tp2&&xielv(h[tp1],h[tp1+1])+eps>q[i].tp2)tp1++;
        dp[q[i].id]=max(dp[q[i].id],q[h[tp1]].x*q[i].a+q[h[tp1]].y*q[i].b);
    }
    cdq(mid+1,r);tp1=l,tp2=mid+1;
    for(int i=l; i<=r; i++)
        if(tp1<=mid &&(q[tp1].x<q[tp2].x||(fabs(q[tp1].x-q[tp2].x)<eps&&q[tp1].y<q[tp2].y)|| tp2>r))
            fz[i]=q[tp1++]; else fz[i]=q[tp2++];
    for(int i=l; i<=r; i++)q[i]=fz[i];
}
int main() {
	scanf("%d%lf", &n, &dp[0]);
	for(int i=1;i<=n;i++) {
		scanf("%lf%lf%lf", &q[i].a, &q[i].b, &q[i].r);
		q[i].tp2=-q[i].a/q[i].b,q[i].id=i;
	}
	sort(q+1,q+1+n,cmp);
	cdq(1,n);
	printf("%.3lf\n", dp[n]-1);
	return 0;
}
/*n^2 dp
//f[i]表示到第i天最多有多少组(a,b)(以当天的rate换算) 
#include<bits/stdc++.h>
#define inf 0x7fffffff
#define ll long long
using namespace std;
int n,s;
double a[100005],b[100005],rate[100005];
double f[100005],ans;
int main(){
	scanf("%d%d",&n,&s);
	for(int i=1;i<=n;i++)
	    scanf("%lf%lf%lf",&a[i],&b[i],&rate[i]);
	ans=s;
	f[1]=s*rate[1]/(a[1]*rate[1]+b[1]);
	for(int i=2;i<=n;i++){
	    for(int j=1;j<i;j++)
	        ans=max(ans,f[j]*a[i]+f[j]/rate[j]*b[i]);
        f[i]=ans*rate[i]/(a[i]*rate[i]+b[i]);
	}
	printf("%.3lf",ans);
	return 0;
}
*/
