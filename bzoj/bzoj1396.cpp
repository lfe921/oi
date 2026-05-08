#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Suffix_Automation{
	struct sam{
		int sz,lst;
		int ch[200005][26],fa[200005],len[200005],siz[200005];
		int id[200005];
		sam() {lst=++sz;}
		void extend(int x,int Id){
			int p=lst,np=lst=++sz;
			len[np]=len[p]+1,siz[np]=1,id[np]=Id;
			for(;p&&!ch[p][x];p=fa[p])ch[p][x]=np;
			if(!p)fa[np]=1;
			else {
				int q=ch[p][x];
				if(len[q]==len[p]+1)fa[np]=q;
				else {
					int nq=++sz;len[nq]=len[p]+1;
					memcpy(ch[nq],ch[q],sizeof(ch[q]));
					fa[nq]=fa[q],fa[q]=fa[np]=nq;
					for(;p&&ch[p][x]==q;p=fa[p])ch[p][x]=nq;
				}
			} 
		}
	}ldy;
}
using namespace Suffix_Automation;
namespace Segment_Tree{
	struct seg_tree{
		int tag;
	}s1[800005],s2[800005];
	void build(int id,int l,int r){
		s1[id].tag=s2[id].tag=0x3f3f3f3f;
		if(l==r)return;int mid=(l+r)>>1;
		build(id<<1,l,mid);
		build(id<<1|1,mid+1,r);
	}
	void modify1(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){
			s1[id].tag=min(s1[id].tag,v);return;
		}
		int mid=(l+r)>>1;
		if(mid>=mr)modify1(id<<1,l,mid,ml,mr,v);else
		if(mid<ml)modify1(id<<1|1,mid+1,r,ml,mr,v);else
		modify1(id<<1,l,mid,ml,mid,v),modify1(id<<1|1,mid+1,r,mid+1,mr,v);
	}
	void modify2(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){
			s2[id].tag=min(s2[id].tag,v);return;
		}
		int mid=(l+r)>>1;
		if(mid>=mr)modify2(id<<1,l,mid,ml,mr,v);else
		if(mid<ml)modify2(id<<1|1,mid+1,r,ml,mr,v);else
		modify2(id<<1,l,mid,ml,mid,v),modify2(id<<1|1,mid+1,r,mid+1,mr,v);
	}
	int query1(int id,int l,int r,int po){
		if(l==r)return s1[id].tag;int mid=(l+r)>>1;
		if(mid>=po)return min(query1(id<<1,l,mid,po),s1[id].tag);
		else return min(query1(id<<1|1,mid+1,r,po),s1[id].tag);
	}
	int query2(int id,int l,int r,int po){
		if(l==r)return s2[id].tag;int mid=(l+r)>>1;
		if(mid>=po)return min(query2(id<<1,l,mid,po),s2[id].tag);
		else return min(query2(id<<1|1,mid+1,r,po),s2[id].tag);
	}
}
using namespace Segment_Tree;
char ss[100005];
int L,cnt[100005],a[200005];
int main(){
//	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
	scanf("%s", ss+1),L=strlen(ss+1),build(1,1,L);
//	cerr<<"read"<<endl;
	for(int i=1;i<=L;i++)ldy.extend(ss[i]-'a',i);
//	cout<<ldy.sz<<endl;
//	cerr<<"build"<<endl;
	for(int i=1;i<=ldy.sz;i++)cnt[ldy.len[i]]++;
	for(int i=1;i<=L;i++)cnt[i]+=cnt[i-1];
	for(int i=ldy.sz;i>=1;i--)a[cnt[ldy.len[i]]--]=i;
//	for(int i=1;i<=ldy.sz;i++)cout<<a[i]<<" ";cout<<endl;
//	cerr<<ldy.sz<<endl;
	for(int i=ldy.sz;i>=1;i--){
		ldy.siz[ldy.fa[a[i]]]+=ldy.siz[a[i]];
	//	printf("%d\n", i);
		if(ldy.siz[a[i]]==1){
			int len=ldy.len[ldy.fa[a[i]]]+1,r=ldy.id[a[i]];
		//	printf("%d %d %d\n", a[i], len, r);
			modify1(1,1,L,r-len+1,r,len);
			modify2(1,1,L,r-ldy.len[a[i]]+1,r-len+1,r+1);
		}
	}
//	cerr<<"pause"<<endl;
	for(int i=1;i<=L;i++){
	//	cout<<query1(1,1,L,i)<<" "<<query2(1,1,L,i)-i<<endl;
		printf("%d\n", min(query1(1,1,L,i),query2(1,1,L,i)-i));
	}
	return 0;
}
