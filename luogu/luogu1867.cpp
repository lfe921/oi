#include <cstdio> 
#include<iostream>
using namespace std;
int n;
double ji,jy,x,y,tot=10,num=1;
//int mi(int x){int sum=1;for(int i=1;i<=x;i++)sum*=2;return sum;}
int main(){
    scanf("%d", &n);
    for(int i=1;i<=n;i++){
        scanf("%lf%lf", &x, &y);
        tot-=x;
        if(tot<=0)break;
        if(tot>=10)tot=10;
        jy+=y;
    }
    while(jy>=num){ji++;jy-=num;num*=2;}
    printf("%d %d\n", (int)ji, (int)jy);//¼¶£¬¾­Ñé
    return 0;
}
