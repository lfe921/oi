/*
有n盏灯环形排列，顺时针依次标号为1~n。初始时刻为0，初始时刻第ii盏灯的亮灭a_i
ai给定，0表示灭，1表示亮.
下一时刻每盏灯的亮灭取决于当前时刻这盏灯与顺时针方向下一盏灯的亮灭。
若两盏灯状态相同，则下一时刻该灯灭，否则该灯亮。
试求时刻t第k盏灯的状态。
*/
#include<bits/stdc++.h>
using namespace std;
int n,t,k,a[3000005];
int main(){
	scanf("%d%d%d", &n, &t, &k);
	for(int i=1;i<=n;i++){
		scanf("%d", &a[i]);
	}
	//?
}
