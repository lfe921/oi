#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<cctype>
#include<cmath>
#include<algorithm>
#define db double
using namespace std;
const int M=507;
inline int rd(){
	int x=0;bool f=1;char c=getchar();
	for(;!isdigit(c);c=getchar()) if(c=='-') f=0;
	for(;isdigit(c);c=getchar()) x=x*10+c-48;
	return f?x:-x;
}
int n,m,tt;
struct Point {
	double x, y;
	Point(double xx = 0.0, double yy = 0.0): x(xx), y(yy) {}
	double length() {return (db)sqrt((db)x*x+(db)y*y);}
	void in() {scanf("%lf%lf", &x, &y);}
	Point operator + (const Point &b) const {return Point(x + b.x, y + b.y);}
	Point operator - (const Point &b) const {return Point(x - b.x, y - b.y);}
	Point operator * (double b) {return Point(x * b, y * b);}
	Point operator / (double b) {return Point(x / b, y / b);}
	double operator * (const Point &b) const {return x * b.x + y * b.y;}//点积* 
	double operator ^ (const Point &b) const {return x*b.y-y*b.x;}//叉积^ 
	double slop() {return y/x;}
}p[M],a[M];
typedef Point Vector;
double area(Point x,Point y,Point z){return (y-x)^(z-x);}
struct Line{
	Point p;
	Vector v;
	Line(Point pp=Point(),Point vv=Point()) {p=pp,v=vv;}
}l[M],s[M];
Point JD(Line x,Line y){//两直线交点.  
	Point u=x.p-y.p;
	double t=(u^y.v)/(y.v^x.v);
	return x.p+x.v*t;
}
bool PX(Line x,Line y){return (y.v^x.v)==0;}//平行.  
bool lineleft(Line x,Line y){
	double tp=(x.v^y.v);
	return (tp>0)||((tp==0)&&(x.v^(y.p-x.p))>0);
}
bool pointright(Point x,Line y){return (y.v^(x-y.p))<=0;}
bool cmp(Line x,Line y){//极角排序. 
	if(x.v.y==0 && y.v.y==0) return x.v.x<y.v.x;//y都为0. 
	if(x.v.y<=0 && y.v.y<=0) return lineleft(x,y);//同在上部. 
	if(x.v.y>0  && y.v.y>0 ) return lineleft(x,y);//同在下部. 
	return x.v.y<y.v.y;//一上一下. 
}
void half_plane_intersection(){
	sort(l+1,l+1+m,cmp);
	int tp=0;
	for(int i=1;i<=m;i++){
		if(i==1||!PX(l[i],l[i-1]))tp++;//平行. 
		l[tp]=l[i]; 
	}
	m=tp;
	int L=1,R=2;
	s[1]=l[1],s[2]=l[2];
	for(int i=3;i<=m;i++){
		for(;(L<R&&pointright(JD(s[R],s[R-1]),l[i]));R--);
		for(;(L<R&&pointright(JD(s[L],s[L+1]),l[i]));L++);
		s[++R]=l[i];
	}
	for(;(L<R&&pointright(JD(s[R],s[R-1]),s[L]));R--);//删除无用平面. 
	if(R-L<=1){puts("0.000");return;}
	tp=0;
	s[L-1]=s[R];
	for(int i=L;i<=R;i++)a[++tp]=JD(s[i],s[i-1]);
		//求出相邻两边的交点，转化为凸包的记录方法. 
	double ans=0;
	for(int i=3;i<=tp;i++)ans+=area(a[1],a[i-1],a[i])*0.5;
	printf("%.3lf\n", ans);
}
int main(){
	int x,y,z,st;
	tt=rd(),n=m=0;
	while(tt--){
		z=rd(),st=n+1;
		while(z--){
			x=rd(),y=rd(),p[++n]=Point(x,y);
			if(n>st) l[++m]=Line(p[n-1],p[n]-p[n-1]);
		}
		l[++m]=Line(p[n],p[st]-p[n]);
	}
	half_plane_intersection();
	return 0;
}
