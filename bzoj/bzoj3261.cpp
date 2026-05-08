#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void print(int x){
	if(x>9)print(x/10);putchar(x%10+'0');
}
inline void write(int x){print(x),putchar('\n');}
char getChar(){char s=getchar();
while(s!='A'&&s!='Q')s=getchar();return s;}
int n,m,sum[600005],root[600005],sz;
struct trie{
	int ch[2],siz;
}t[15000000];
void insert(int &id,int pre,int v){
	int x=id=++sz,tmp;t[x].siz=t[pre].siz+1;
	for(int i=23;i>=0;i--){
		tmp=v&(1<<i)?1:0;
		t[x].ch[!tmp]=t[pre].ch[!tmp],t[x].ch[tmp]=++sz;
		x=t[x].ch[tmp],pre=t[pre].ch[tmp],t[x].siz=t[pre].siz+1;
	}
}
int query(int l,int r,int x){
	int ret=0,tmp;l=root[l],r=root[r];
	for(int i=23;i>=0;i--){
		tmp=(x&(1<<i))?0:1;
		if(t[t[r].ch[tmp]].siz-t[t[l].ch[tmp]].siz)
			ret|=(1<<i),l=t[l].ch[tmp],r=t[r].ch[tmp];
		else l=t[l].ch[tmp^1],r=t[r].ch[tmp^1];
	}
	return ret;
}
void out(int x){
	cout<<t[x].siz<<" "<<t[x].ch[0]<<" "<<t[x].ch[1]<<endl;
	if(t[x].ch[0])out(t[x].ch[0]);if(t[x].ch[1])out(t[x].ch[1]);
}
int main(){
	n=read()+1,m=read();char s;insert(root[1],root[0],0);
	for(int i=2;i<=n;i++)
		sum[i]=sum[i-1]^read(),insert(root[i],root[i-1],sum[i]);
	for(int i=1,x,l,r;i<=m;i++){
		s=getChar();if(s=='Q')l=read(),r=read(),x=read(),write(query(l-1,r,x^sum[n]));
		else x=read(),n++,sum[n]=sum[n-1]^x,insert(root[n],root[n-1],sum[n]);
	}
	return 0;
}
