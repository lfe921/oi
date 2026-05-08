/*
随机增量法求最小圆覆盖. 
三重循环. 
令ci为前i个点的覆盖圆，新加入一个点i+1时，若其在圆内，跳过，若其在圆外，修改圆心使i+1在圆c(i+1)上. 
检查之前的点，令ci为前i个点的覆盖圆，且点j在圆周上，若第i+1个点无法被圆覆盖，修改圆心使点i+1和点j都在圆周上. 
检查之前的点，令ci为前i个点的覆盖圆，且点j和点k在圆周上，若第i+1个点无法被圆覆盖，修改圆心使点i+1和点j、点k都在圆周上. 
*/
#include<bits/stdc++.h>
#define db double
#define eps 1e-8
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct Point{
	double x,y;
	Point operator + (const Point &b) const {return (Point){x+b.x,y+b.y};}
	Point operator - (const Point &b) const {return (Point){x-b.x,y-b.y};}
	Point operator / (const double &b) const {return (Point){x/b,y/b};}
	double dis(const Point &b) const {return sqrt((x-b.x)*(x-b.x)+(y-b.y)*(y-b.y));}
}p[100005];
int n;double r;
Point center(Point a,Point b,Point c){//外心. 
	double a1,a2,b1,b2,c1,c2;Point ret;
	a1=2*(b.x-a.x),b1=2*(b.y-a.y),c1=(b.x*b.x)-(a.x*a.x)+(b.y*b.y)-(a.y*a.y);
	a2=2*(c.x-a.x);b2=2*(c.y-a.y);c2=(c.x*c.x)-(a.x*a.x)+(c.y*c.y)-(a.y*a.y);
	if(fabs(a1)<eps)ret.y=c1/b1,ret.x=(c2-ret.y*b2)/a2;else
	if(fabs(b1)<eps)ret.x=c1/a1,ret.y=(c2-ret.x*a2)/b2;else
	ret.x=(c2*b1-c1*b2)/(a2*b1-a1*b2),ret.y=(c2*a1-c1*a2)/(b2*a1-b1*a2);
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++)scanf("%lf%lf", &p[i].x, &p[i].y);
	random_shuffle(p+1,p+1+n);
	Point tmp=p[1];
	for(int i=2;i<=n;i++)if(p[i].dis(tmp)>r+eps){
		tmp=(p[i]+p[1])/2,r=p[i].dis(tmp);
		for(int j=2;j<i;j++)if(p[j].dis(tmp)>r+eps){
			tmp=(p[i]+p[j])/2,r=p[i].dis(tmp);
			for(int k=1;k<j;k++)if(p[k].dis(tmp)>r+eps){
				tmp=center(p[i],p[j],p[k]),r=p[i].dis(tmp);
			}
		}
	}
	printf("%.10lf\n%.10lf %.10lf\n", r, tmp.x, tmp.y);
	return 0;
}
