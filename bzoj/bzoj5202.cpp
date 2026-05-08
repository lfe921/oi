//斜着构造然后再补充剩下部分即可.
#include<bits/stdc++.h>
#define maxx 107
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int casenum,casei,xx,xy,xz,a[3];
bool v[maxx][maxx];
struct mmp {
	int v[3];
	mmp(int x,int y,int z) {v[0]=x,v[1]=y,v[2]=z;}
};
vector<mmp>vt;
void swap2(int x,int y) {
	int g=vt.size();
	for(int i=0; i<g; ++i) {
		swap(vt[i].v[x],vt[i].v[y]);
	}
}
int main() {
	a[0]=read(),a[1]=read(),a[2]=read();
	sort(a,a+3);
	if(a[0]*a[1]<a[2])return puts("-1"),0;
	int cnt=a[2]-a[1];
	for(int i=1; i<=a[0]; ++i) {
		vt.push_back(mmp(i,i,1));
		v[i][i]=1;
	}
	for(int i=a[0]+1; i<=a[1]; ++i) {
		vt.push_back(mmp(1,i,1));
		v[1][i]=1;
	}
	for(int i=1; i<=a[0]; i++) {
		for(int j=1; j<=a[1]; j++) {
			if(v[i][j]==0&&cnt) {
				cnt--;
				vt.push_back(mmp(i,j,1));
				v[i][j]=1;
			}
		}
	}
	if(xx>=max(xy,xz)) {
		if(xz<xy)swap2(0,1);
	} else if(xz>=max(xx,xy)) {
		swap2(0,2);
		if(xx<xy)swap2(1,2);
	} else {
		swap2(1,2);
		if(xz<xx)swap2(0,2);
	}
	printf("%d\n",(int)vt.size());
	for(int i=0; i<(int)vt.size(); i++) {
		printf("%d %d %d\n",vt[i].v[0],vt[i].v[1],vt[i].v[2]);
	}
	return 0;
}
