/*观察：D最大不过7，然后我们又有上面那个算法，
所以现在考虑用这个条件来优化转移。
设dp(i,Perm)，其中Perm表示从i-maxd+1吃到第i个小笼包的顺序，
i表示当前正在处理第i个。
则这样就可以状态转移了，每一次向前推进一位，然后对于前面的排列，
我们试图插入新的小笼包，并且计算新的小笼包在其中造成的贡献。（被泼到，泼别人）
（官方说是一个多项式，算了也别管了）
这种新的状压方式学到了。
不过可能看的时候会有疑问：k为什么会到7呢？
还是要考虑到原来整个排列全被枚举的情况。*/
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cstring>
#include <cctype>
#define INF 2000000000
using namespace std;
typedef long long ll;
int f[2][7000000]= {0},permu[10],permu2[10]; //在第i次吃第j个小笼包
int n,d[105],a[105];
int read() {
	int f=1,x=0;
	char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-')f=-f;
		c=getchar();
	}
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
	return f*x;
}
void init_permu() {
	for(int j=0; j<7; j++)
		permu[j]=j;
}
int ptoi(int *L) {
	int res=0;
	for(int i=0; i<7; i++)
		res=res*10+L[i];
	return res;
}
void init() {
	n=read();
	for(int i=0; i<n; i++)d[i]=read();
	for(int i=0; i<n; i++)a[i]=read();
}
void solve() {
	for(int i=0; i<n; i++) {
		init_permu();
		int B=(i&1),B_=(B^1),cnt,code1,code2;
		do {
			code1=ptoi(permu);
			for(int k=0; k<=7; k++) {
				//枚举新加入的位置
				cnt=0;
				int contribution=0;
				//在第i个被吃掉之前他被泼到的
				for(int kk=0; kk<k; kk++) {
					int loc=i-1-permu[kk];
					if(loc>=0&&permu[kk]+1<=d[loc])
						contribution+=a[loc];
					if(permu[kk]<6)
						permu2[cnt++]=permu[kk]+1;
				}
				permu2[cnt++]=0;
				//在第i个被吃掉之后他被泼到的
				for(int kk=k; kk<7; kk++) {
					int loc=i-1-permu[kk];
					if(loc>=0&&permu[kk]+1<=d[i])
						contribution+=a[i];
					if(permu[kk]<6)
						permu2[cnt++]=permu[kk]+1;
				}
				code2=ptoi(permu2);
				f[B_][code2]=max(f[B_][code2],f[B][code1]+contribution);
			}
			f[B][code1]=0;
		} while(next_permutation(permu,permu+7));
	}
	int ans=0;
	init_permu();
	do {
		ans=max(ans,f[n&1][ptoi(permu)]);
	} while(next_permutation(permu,permu+7));
	printf("%d\n",ans);
}
int main() {
	init();
	solve();
	return 0;
}
