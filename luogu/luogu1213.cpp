/*#include<bits/stdc++.h>
using namespace std;
int b[10000];
void out()
{
    for(int i=1;i<=9;i++)
    if(b[i]>0)
    for(int j=1;j<=b[i];j++)
    cout<<i<<" ";
}
int main()
{int a[100];
    for(int i=1;i<=9;i++)
    {cin>>a[i];
     a[i]=a[i]/3;
    }
    for(int p1=0;p1<=3;p1++)
    for(int p2=0;p2<=3;p2++)
    for(int p3=0;p3<=3;p3++)
    for(int p4=0;p4<=3;p4++)
    for(int p5=0;p5<=3;p5++)
    for(int p6=0;p6<=3;p6++)
    for(int p7=0;p7<=3;p7++)
    for(int p8=0;p8<=3;p8++)
    for(int p9=0;p9<=3;p9++)
    if((p1+p2+p4)%4==(4-a[1])%4&&(p1+p2+p3+p5)%4==(4-a[2])%4&&(p2+p3+p6)%4==(4-a[3])%4&&(p1+p4+p5+p7)%4==(4-a[4])%4&&
    (p1+p3+p5+p7+p9)%4==(4-a[5])%4&&(p3+p5+p6+p9)%4==(4-a[6])%4&&(p4+p7+p8)%4==(4-a[7])%4&&(p5+p7+p8+p9)%4==(4-a[8])%4&&
    (p6+p8+p9)%4==(4-a[9])%4)
    {b[1]=p1;
    b[2]=p2;
    b[3]=p3;
    b[4]=p4;
    b[5]=p5;
    b[6]=p6;
    b[7]=p7;
    b[8]=p8;
    b[9]=p9;
    out();
    }
}*/
#include<bits/stdc++.h>
#define rep(i,a,b) for(i=a;i<=b;i++)
#define rrp(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
int a[10],b[10],i1,i2,i3,i4,i5,i6,i7,i8,i9;
bool check() {
	if((a[1]+i1+i2+i4)%4==0)
	if((a[2]+i1+i2+i3+i5)%4==0)
	if((a[3]+i2+i3+i6)%4==0)
	if((a[4]+i1+i4+i5+i7)%4==0)
	if((a[5]+i1+i3+i5+i7+i9)%4==0)
	if((a[6]+i3+i5+i6+i9)%4==0)
	if((a[7]+i4+i7+i8)%4==0)
	if((a[8]+i5+i7+i8+i9)%4==0)
	if((a[9]+i6+i8+i9)%4==0)
	return 1;
	return 0;
}
int main() {
	rrp(i,1,9)scanf("%d", &a[i]),a[i]/=3;
	rep(i1,0,3)rep(i2,0,3)rep(i3,0,3)
	rep(i4,0,3)rep(i5,0,3)rep(i6,0,3)
	rep(i7,0,3)rep(i8,0,3)rep(i9,0,3)
	if(check()) {
		b[1]=i1,b[2]=i2,b[3]=i3;
		b[4]=i4,b[5]=i5,b[6]=i6;
		b[7]=i7,b[8]=i8,b[9]=i9;
		rrp(i,1,9)rrp(j,1,b[i])printf("%d ", i);
		return 0;
	}
	return 0;
}
