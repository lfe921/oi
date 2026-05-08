/*
首先我们注意到，对一个序列按分割点分开以后分别冒泡其实就相当于对整个序列进行冒泡. 
每一个元素都会对复杂度贡献1，除非一个元素两边的分割点都出现了。因此我们可以完全忽略快排的递归过程. 
只需考虑每个元素在经历几趟冒泡排序之后两边的分割点都出现了. 
考虑一个分割点，不妨就是在i,i+1之间的这个分割点，他在几趟冒泡排序之后会出现呢? 
出现了这个分割点，说明前i小的元素都已经在前i个了，我们记前i小的元素一开始最大的下标为x，则在x-i趟冒泡之后就会把x挪到前i个位置. 
																						(因为每趟冒泡一定会使x的下标-1). 
也就是说i,i+1之间的分割点会在x-i趟冒泡之后出现。而第i个元素的贡献就是它左右分割点出现时间的最大值. 
还要注意一些细节，比如某个元素两边的分割点出现时间为0，即一趟冒泡也没进行之前就已经排好了，但是我们的函数过程是一上来一定先冒泡一遍，因此也要贡献1. 
																										(当然，除非n=1，答案为0，直接退出) 
*/
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,mx[100005];long long ans;
struct node{
	int x,id;
}a[100005];
bool cmp(node A,node B){return A.x==B.x?A.id<B.id:A.x<B.x;}
int main(){
	n=read();if(n==1)return puts("0"),0;
	for(int i=1;i<=n;i++)
		a[i].x=read(),a[i].id=i;
	sort(a+1,a+1+n,cmp);int mxx=0;
	for(int i=1;i<=n;i++)
		mxx=max(mxx,a[i].id),mx[i]=mxx-i;
	for(int i=1,x;i<=n;i++){
		x=max(mx[i-1],mx[i]);
		if(!x)x=1;ans+=x;
	}
	printf("%lld\n", ans);
	return 0;
}
/*
7
20
2
3
4
9
8
7
*/
