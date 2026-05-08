#include<bits/stdc++.h>
using namespace std;
int n,l[1000005],m,ans;
char ss[1000005];
void Manacher(){
	for(int i=1,po=0,mxr=0;i<=m;i++){
		l[i]=(i<mxr)?min(l[(po<<1)-i],mxr-i):1;
		for(;ss[i+l[i]]==ss[i-l[i]];l[i]++);
		if(i+l[i]>mxr)mxr=i+l[i],po=i; 
	}
}
struct node {int id,v;} a[500005];
bool cmp(node A,node B) {return A.v<B.v;}
#include<set>
set<int> st;
int main(){
//	freopen("test.in","r",stdin);
	scanf("%d%s", &n, ss+1),m=n<<1|1;
	for(int i=n;i>=1;i--)ss[i*2]=ss[i],ss[i*2-1]='*';
	ss[0]='#',ss[m]='*',ss[m+1]='$';
//	for(int i=1;i<=m;i++)putchar(ss[i]);puts("");
	Manacher();
	for(int i=1;i<=n;i++)l[i]=(l[(i<<1)+1]-1)>>1;
	//l[i]:i和i+1中间的位置的最长回文串(只算字母) 
	for(int i=1;i<=n;i++)a[i]=(node){i,i-l[i]};
	sort(a+1,a+1+n,cmp);int it;
	for(int i=1,top=1;i<=n;i++){
		for(;top<=n&&a[top].v<=i;top++)st.insert(a[top].id);
		it=(*--st.upper_bound(i+l[i]/2));//返回第一个大于的元素. 
		if(it!=*st.begin())ans=max(ans,it-i);
	}
	printf("%d\n", ans*4);
	return 0;
}
