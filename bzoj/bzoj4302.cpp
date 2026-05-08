/*
构造题。首先旋转一下令 n <= m，显然， 最后答案中覆盖的块一定都是 1 * x 的. 
其实整个问题的答案就是覆盖了障碍点的 上， 下， 左， 右 四个点的四个块的长度. 
这时候情况数就很少了， 分类讨论一下就好了. 
1）（障碍物）上面的点向上， 下面的点向下， 这时候剩下的点分两种情况： 
	1， 全部按照 (n + 1) / 2的方式竖着排列 
	2, 所有左边的点向左连， 右边的点向右连（其实第2种情况更优当且仅当是一个边长为奇数的正方形且障碍点在中间）
2）（障碍物）上面的点和下面的点都向 左边和右边中更近的那一边连 ， 这时候剩下的点（就是障碍物左边的所有点或者是右边的所有点）分两种情况： 
	1， 全部按照 (n + 1) / 2的方式竖着排列 
	2, 所有点都向左边/ 右边连
*/
#include<cstdio>
#define min(a,b) (a<b?a:b)
#define max(a,b) (a>b?a:b)
#define read scanf("%d%d%d%d", &n, &m, &x, &y)!=EOF
#define print printf("%d\n", min(max(min((n+1)/2,max(y-1,m-y-1)),max(x-1,n-x)),max(min(y,m-y+1),min((n+1)/2,max(y-1,m-y)))))
#define check if(n>m)n^=m^=n^=m,x^=y^=x^=y;
using namespace std;
int main(){for(int n,m,x,y;read;print)check return 0;}
