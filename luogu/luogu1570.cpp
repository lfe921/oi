/*
0-1分数规划：
设最终答案为R，x[i]为0或1，则 Σ(v[i]*x[i]) / Σ(c[i]*x[i]) = R
即 Σ(v[i]*x[i]) - Σ(c[i]*x[i]*R) =0
即 Σ[(v[i]*x[i]) - (c[i]*x[i]*R)] =0
设 f(R)= Σ[(v[i]*x[i]) - (c[i]*x[i]*R)]
二分R，求f(R)=0
当f(R)<0时，R偏大
当f(R)>0时，R偏小
计算每一对 v[i]- (c[i]*R)，排序求前m大的和即为f(R) 。
*/
#include<iostream> 
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>  
using namespace std;  
int w[12000],v[12000];  
double total[12000];  
int n,k;  
int deal(double num){  
    int i;  
    double sum=0;  
    for(i=0;i<n;i++){  
        total[i]=v[i]-num*w[i];  
    }  
    sort(total,total+n);  
    for(i=0;i<k;i++){  
        sum+=total[n-1-i];  
    }  
    return sum>=0;  
}  
double reach(double end){  
    int i;  
    double l=0,r=end,mid;  
    for(i=0;i<100;i++){  
        mid=(l+r)/2;  
        if(deal(mid))  
           l=mid;  
        else  
           r=mid;  
    }  
    return l;  
}  
int main(){  
    double max,temp;
    int i;
    while(~scanf("%d%d",&n,&k)){  //读到文件结尾 
        max=0;
        for(i=0;i<n;i++){
            scanf("%d",&v[i]);
        }
        for(i=0;i<n;i++){
            scanf("%d",&w[i]);
        }
        for(i=0;i<n;i++){
               temp=v[i]/w[i]; 
               if(temp>=max)
                  max=temp;
        }  
        printf("%.3lf\n",reach(max));  
    }  
    return 0;  
}
/*伪程序 （有时候c【i】更大，但a【i】/c【i】小时，会更大） 
#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
int n,m;
struct coffee{
	int v,c;
	double ave;
}a[201];
bool cmp(coffee A,coffee B){
	return A.ave>B.ave;
}
int vv,cc;
double ans;
int main(){
	scanf("%d%d", &n, &m);
	for(int i=1;i<=n;i++)
	scanf("%d", &a[i].v);
	for(int i=1;i<=n;i++)
	scanf("%d", &a[i].c);
	for(int i=1;i<=n;i++)
	a[i].ave=(double)(a[i].v)/(double)(a[i].c);
	sort(a+1,a+1+n,cmp);
	for(int i=1;i<=m;i++){
		vv+=a[i].v;
		cc+=a[i].c;
	}
	ans=(double)vv/(double)cc;
	printf("%f", ans);
} */
