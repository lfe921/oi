#include<bits/stdc++.h>
using namespace std;
inline char get(){
	static char rd[20000000],*l=rd,*r=rd;
	return l==r&&(r=(l=rd)+fread(rd,1,20000000,stdin),l==r)?EOF:*l++;
}
template<typename T> inline void read(T &x){
	x=0;bool f=0;char ch=get();
	for(;ch<'0'||ch>'9';ch=get())f|=ch=='-';
	for(;ch>='0'&&ch<='9';ch=get())x=(x<<1LL)+(x<<3LL)+ch-'0';
	x=f?-x:x;
}
int m,endpo[500005],Q,L,R,X,Y;
struct node{
	int cnt,pos;
	inline node operator + (const node &B) const {return cnt>=B.cnt?(node){cnt,pos}:B;}
}ans;
struct seg_tree{
	int ls,rs;node v;
}t[5000005];
int root[1100005],sz;
void insert(int &id,int l,int r,int po){
	if(!id)id=++sz;
	if(l==r){t[id].v.cnt++,t[id].v.pos=po;return;}
	int mid=(l+r)>>1;
	if(mid>=po)insert(t[id].ls,l,mid,po);
	else insert(t[id].rs,mid+1,r,po);
	t[id].v=t[t[id].ls].v+t[t[id].rs].v;
}
int merge(int id1,int id2,int l,int r){
	if(!id1||!id2)return id1|id2;int id=++sz;
	if(l==r){t[id].v=t[id1].v,t[id].v.cnt+=t[id2].v.cnt;return id;}
	int mid=(l+r)>>1;
	t[id].ls=merge(t[id1].ls,t[id2].ls,l,mid);
	t[id].rs=merge(t[id1].rs,t[id2].rs,mid+1,r);
	t[id].v=t[t[id].ls].v+t[t[id].rs].v;
	return id;
}
node query(int id,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return t[id].v;int mid=(l+r)>>1;
	if(mid>=qr)return query(t[id].ls,l,mid,ql,qr);else
	if(mid<ql)return query(t[id].rs,mid+1,r,ql,qr);else
	return query(t[id].ls,l,mid,ql,mid)+query(t[id].rs,mid+1,r,mid+1,qr);
}
struct Sam{
	int lst,tot;
	int fa[1100005],ch[1100005][26],mx[1100005];
	Sam() {lst=tot=1;}
	void Else(int p,int q,int x){
		int nq=++tot;mx[nq]=mx[p]+1;
		fa[nq]=fa[q],fa[q]=nq;
		memcpy(ch[nq],ch[q],sizeof(ch[q]));
		for(;p&&ch[p][x]==q;p=fa[p])ch[p][x]=nq;
	}
	void extend(int x){
		if(ch[lst][x]){
			int p=lst,q=ch[p][x];
			mx[q]==mx[p]+1?(void)(lst=q):(void)(Else(p,q,x),lst=tot);
		}
		else {
			int p=lst,np=lst=++tot;mx[np]=mx[p]+1;
			for(;p&&!ch[p][x];p=fa[p])ch[p][x]=np;
			if(!p){fa[np]=1;return;}int q=ch[p][x];
			mx[q]==mx[p]+1?(void)(fa[np]=q):(void)(Else(p,q,x),fa[np]=tot);
		}
	}
	int f[1100005][21],block[1100005],Q[1100005];
	void build(){
		for(int i=2;i<=tot;i++)f[i][0]=fa[i];
		for(int j=1;j<=20;j++)
			for(int i=2;i<=tot;i++)f[i][j]=f[f[i][j-1]][j-1];
		for(int i=1;i<=tot;i++)block[mx[i]]++;
		for(int i=1;i<=tot;i++)block[i]+=block[i-1];
		for(int i=tot;i>=1;i--)Q[block[mx[i]]--]=i;
		for(int i=tot;i>=2;i--)root[fa[Q[i]]]=merge(root[fa[Q[i]]],root[Q[i]],1,m);
	}
	int find(int l,int r){
		int po=endpo[r],len=r-l+1;
		for(int i=20;i>=0;i--)
			if(mx[f[po][i]]>=len)po=f[po][i];
		return po;
	}
}ldy;
int getstr(char *s){
	int len=0;for(char C=get();C!='\n';C=get())s[++len]=C;return len;
}
char S[500005];
int main(){
	for(int i=1,len=getstr(S);i<=len;i++)
		ldy.extend(S[i]-'a'),endpo[i]=ldy.lst;
	read(m);
	for(int i=1,j,len;i<=m;i++)
		for(ldy.lst=1,j=1,len=getstr(S);j<=len;j++)
			ldy.extend(S[j]-'a'),insert(root[ldy.lst],1,m,i);
	for(ldy.build(),read(Q);Q--;printf("%d %d\n", ans.pos, ans.cnt)){
		read(L),read(R),read(X),read(Y);
		ans=query(root[ldy.find(X,Y)],1,m,L,R),ans.pos=max(ans.pos,L);
	}
	return 0;
}
