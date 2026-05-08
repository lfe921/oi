#include<bits/stdc++.h>
using namespace std;
long long a[30][30];
int hx,hy,ex,ey;
bool b[30][30];	
int pos[8][2]={{-1,2},{-1,-2},{-2,1},{-2,-1},{1,2},{1,-2},{2,-1},{2,1}};
int main(){
	scanf("%d%d%d%d", &ex, &ey, &hx, &hy);ex++;ey++;hx++;hy++; 
	for(int i=0;i<8;i++){
		if(hx+pos[i][0]>=0&&hx+pos[i][0]<=ex&&hy+pos[i][1]>=0&&hy+pos[i][1]<=ey)
			b[hx+pos[i][0]][hy+pos[i][1]]=1;
	}a[1][1]=1;b[hx][hy]=1;
	for(int i=1;i<=ex;i++)
		for(int j=1;j<=ey;j++)
			if(!b[i][j]){
				a[i][j]+=a[i-1][j]+a[i][j-1];
				//cout<<i<<" "<<j<<" "<<a[i][j]<<endl;
			}	
//	for(int i=0;i<=ex;i++){
//		for(int j=0;j<=ey;j++)cout<<a[i][j]<<" ";
//		cout<<endl;
//	}
	printf("%lld\n", a[ex][ey]);
	return 0;
}
