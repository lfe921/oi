//https://www.cnblogs.com/BLADEVIL/p/3679653.html
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct trie{
	int ch[2],cnt;
}t[420005];
int tt[35],sz=1,root[12005];
void insert(int &id,int pre,int v){
	int now=id=++sz;t[id]=t[pre];
	for(int i=0;i<=30;i++,v>>=1)tt[i]=v&1;
	for(int i=30;i>=0;i--){
		pre=t[pre].ch[tt[i]];
		now=t[now].ch[tt[i]]=++sz;
		t[now]=t[pre],t[now].cnt++;
	}
}
void out(int id){
	printf("%d %d %d %d\n", id, t[id].ch[0], t[id].ch[1], t[id].cnt);
	if(t[id].ch[0])out(t[id].ch[0]);if(t[id].ch[1])out(t[id].ch[1]);
}
int n,m,a[12005],block,from[12005],f[120][12005],ans;
int qry(int id1,int id2,int v){
	for(int i=0;i<=30;i++,v>>=1)tt[i]=v&1;
	int ret=0;for(int i=30;i>=0;i--){
		if(t[t[id2].ch[!tt[i]]].cnt-t[t[id1].ch[!tt[i]]].cnt)
			id1=t[id1].ch[!tt[i]],id2=t[id2].ch[!tt[i]],ret+=(1<<i);
		else id1=t[id1].ch[tt[i]],id2=t[id2].ch[tt[i]];
	}
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),block=sqrt(n);
	for(int i=1;i<=n;i++){
		a[i]=a[i-1]^read();
		insert(root[i],root[i-1],a[i]);
	//	out(root[i]);
	}
	for(int j=1;j<=n;j++){
		from[j]=(j-1)/block+1;
		for(int i=1;i<=from[j];i++){
			f[i][j]=max(f[i][j-1],qry(root[(i-1)*block],root[j],a[j]));
		}
	}
	for(int x,y,l,r,ret=0;m--;){
		x=read(),y=read();
		l=min((((ll)x+ret)%n)+1,(((ll)y+ret)%n)+1)-1;
		r=max((((ll)x+ret)%n)+1,(((ll)y+ret)%n)+1);
		ret=from[l]<from[r]?f[from[l]+1][r]:0;
		for(int i=l,mx=min(r,from[l]*block);i<=mx;i++){
			ret=max(ret,qry(root[l-1],root[r],a[i]));
		}
		printf("%d\n", ret);
	}
	return 0;
}
