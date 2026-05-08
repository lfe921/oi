/*
用莫队，将左端点分块，每个块中的右端点从小到大有序。对于左端点在一个块中的一起处理. 
刚开始将莫队的左右端点都定位在块的右端点. 
对于每个权值的数维护两个参ls,rs，表示向左，右延伸的最长距离. 
ls[x]=ls[x-1]+1   rs[x]=rs[x+1]+1. 
然后用ls[x]+rs[x]-1. 
更新答案。注意还要用此时的答案取更新这段连续权值区间的左右端点，因为在加入点一定是利用左右端点去更新. 
如果当前询问的右端点<当前的右端点，那么就将当前的右端点后移。并按照上述方式更新. 
然后我们考虑当前询问的左端点到还不在当前区间中的点的贡献. 
因为左端点的前后移动是不固定的，所以我们每次加入这些点的贡献，计算出当前询问的贡献，然后需要再回撤这些操作。保证每次左端点都停在块的右端点. 
因为同一块的左端点的移动区间不超过O(√n). 
 ，所以最后的时间复杂度是O(m√n). 
*/
#include<bits/stdc++.h>
#define _ 100005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,a[_],block[_],ANS[_],lmx[_],rmx[_];
struct query{int l,r,id;}q[_];
struct remember{int p,x;}s[_];
bool cmp(query A,query B){return block[A.l]==block[B.l]?A.r<B.r:A.l<B.l;}
int main(){
	n=read(),m=read();int sqt=sqrt(n);
	for(int i=1;i<=n;i++)
		a[i]=read(),block[i]=(int)((i-1)/sqt)+1;
	for(int i=1;i<=m;i++)
		q[i].l=read(),q[i].r=read(),q[i].id=i;
	sort(q+1,q+1+m,cmp);
	int l,r,ans,anss,top;
	for(int i=1;i<=m;i++){
		if(block[q[i].l]!=block[q[i-1].l]){
			memset(lmx,0,sizeof(lmx));
			memset(rmx,0,sizeof(rmx));
			l=r=block[q[i].l]*sqt,ans=0;
		}
		for(r++;r<=q[i].r;r++){
			lmx[a[r]]=lmx[a[r]-1]+1;
			rmx[a[r]]=rmx[a[r]+1]+1;
			int tmp=lmx[a[r]]+rmx[a[r]]-1;
			rmx[a[r]-lmx[a[r]]+1]=tmp;
			lmx[a[r]+rmx[a[r]]-1]=tmp;
			ans=max(ans,tmp);
		}
		anss=ans,top=0,r--;
		for(int j=q[i].l;j<=min(q[i].r,l);j++){
			lmx[a[j]]=lmx[a[j]-1]+1;
			rmx[a[j]]=rmx[a[j]+1]+1;
			int tmp=lmx[a[j]]+rmx[a[j]]-1;
			int lft=a[j]-lmx[a[j]]+1;
			int rit=a[j]+rmx[a[j]]-1;
			s[++top]=(remember){lft,rmx[lft]};
			s[++top]=(remember){rit,lmx[rit]};
			rmx[lft]=tmp,lmx[rit]=tmp,anss=max(anss,tmp);
		}
		for(int j=top;j>=1;j--){//注意一定从top到1,这样子才是改回最初的状态.  
			if(j&1)rmx[s[j].p]=s[j].x;
			else lmx[s[j].p]=s[j].x;
		}
		for(int j=q[i].l;j<=min(q[i].r,l);j++)
			lmx[a[j]]=rmx[a[j]]=0;
		ANS[q[i].id]=anss;
	}
	for(int i=1;i<=m;i++)printf("%d\n", ANS[i]);
	return 0;
}
