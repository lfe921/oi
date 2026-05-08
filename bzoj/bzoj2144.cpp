#include<bits/stdc++.h>
#define sw(a,b) a^=b^=a^=b
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct point{
	int x,y,z;
	bool operator == (const point &B) const {return x==B.x&&y==B.y&&z==B.z;}
}st,ed,root1,root2;
int dep,dep1,dep2,l,r,mid,ans;
point fa(point now,int k){
	for(int dis1,dis2,step;k;dep+=step){
		dis1=now.y-now.x,dis2=now.z-now.y;
		if(dis1==dis2)return now;
		if(dis1>dis2){
			step=min((dis1-1)/dis2,k);//-1:不能走到同一点.  
			now.z-=step*dis2,now.y-=step*dis2,k-=step;
		}
		else {
			step=min((dis2-1)/dis1,k);
			now.x+=step*dis1,now.y+=step*dis1,k-=step;
		}
	}
	return now;
}
int main(){
	st.x=read(),st.y=read(),st.z=read();
	ed.x=read(),ed.y=read(),ed.z=read();
	if(st.x>st.y)sw(st.x,st.y);
	if(st.x>st.z)sw(st.x,st.z);
	if(st.y>st.z)sw(st.y,st.z);
	if(ed.x>ed.y)sw(ed.x,ed.y);
	if(ed.x>ed.z)sw(ed.x,ed.z);
	if(ed.y>ed.z)sw(ed.y,ed.z);
	dep=0,root1=fa(st,1000000000),dep1=dep;
	dep=0,root2=fa(ed,1000000000),dep2=dep;
	if(!(root1==root2))return puts("NO"),0;
	if(dep1<dep2)swap(st,ed),sw(dep1,dep2);
	for(st=fa(st,dep1-dep2),l=0,r=dep2;l<=r;){
		mid=(l+r)>>1;
		if(fa(st,mid)==fa(ed,mid))ans=mid,r=mid-1;
		else l=mid+1;
	}
	printf("YES\n%d\n", (ans<<1)+dep1-dep2);
	return 0;
}
