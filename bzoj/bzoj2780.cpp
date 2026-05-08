#include<bits/stdc++.h>
#define _ 200005
using namespace std;
char s[_];
int T,Q,n,root,sz,last,p,np,q,nq,ans;
int ch[_][130],fa[_],len[_],idbelong[_],cnt[_];
void extend(int id) {
	last=root;
	for (int i=0; i<n; ++i) {
		int x=s[i];p=last;
		np=++sz,last=np;
		len[np]=len[p]+1;
		while (p&&!ch[p][x])ch[p][x]=np,p=fa[p];
		if(!p)fa[np]=root;
		else {
			q=ch[p][x];
			if(len[q]==len[p]+1)fa[np]=q;
			else {
				nq=++sz,len[nq]=len[p]+1;
				memcpy(ch[nq],ch[q],sizeof(ch[q]));
				fa[nq]=fa[q],cnt[nq]=cnt[q];
				idbelong[nq]=idbelong[q];
				while(ch[p][x]==q)ch[p][x]=nq,p=fa[p];
				fa[np]=fa[q]=nq;
			}
		}
		p=np;
		while (p&&idbelong[p]!=id) {
			idbelong[p]=id;
			++cnt[p];
			p=fa[p];
		}
	}
}
int sam() {
	p=root;
	for (int i=0; i<n; ++i) {
		int x=s[i];
		if (!ch[p][x]) return 0;
		else p=ch[p][x];
	}
	return cnt[p];
}
int main() {
	scanf("%d%d",&T,&Q);
	root=++sz;
	while (T) {
		scanf("%s",s);
		n=strlen(s);
		extend(T);
		--T;
	}
	while (Q--) {
		scanf("%s",s);
		n=strlen(s);
		ans=sam();
		printf("%d\n",ans);
	}
}
/*
3 3
abcabcabc
aaa
aafe
abc
a
ca
*/
