#include<bits/stdc++.h>
#define inf 0.0000001
using namespace std;
double a[205],l,r;int n;
double y(double x){
	double ret=a[0];
	for(int i=1;i<=n;i++)
		ret*=x,ret+=a[i];
	return ret;
}
double fen(double l,double r){
	if(r-l<=inf)return r;
	double ll=(r-l)/3+l,rr=2*(r-l)/3+l;
	if(y(rr)>=y(ll))return fen(ll,r);
	else return fen(l,rr);
}
int main(){
	scanf("%d%lf%lf", &n, &l, &r);
	for(int i=0;i<=n;i++)scanf("%lf", &a[i]);
	printf("%.5lf\n", fen(l,r));
	return 0;
}
