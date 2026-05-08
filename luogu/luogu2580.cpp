#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstring>
using namespace std;
struct node{
	int a[27];
	int vis;
	int num;
}b[5000005];
char c[55];
int n,m,cnt=0;//cnt:节点编号
void build(){
	int st=0,l=strlen(c);
	for(int i=0;i<l;i++){
		if(!b[st].a[c[i]-'a'])b[st].a[c[i]-'a']=++cnt;
		st=b[st].a[c[i]-'a'];
		b[st].num++;
	}
}
int check() {
	int st=0,l=strlen(c);
	for(int i=0; i<l; i++) {
		if(!b[st].a[c[i]-'a']) return 0;//若根本没有这个单词经过，当前点的下一位没这个，就叫错了
		st=b[st].a[c[i]-'a'];//否则往下走
	}
	if(b[st].vis) return 1;//访问过了 重复
	b[st].vis=1;//否则现在第一次访问标记
	return 2;
}
void read(){
	scanf("%d", &n);
	for(int i=1; i<=n; i++) {scanf("%s", c);build();}
	scanf("%d", &m);
}
void write(){
	for(int i=1; i<=m; i++) {
		scanf("%s", c);
		int x=check();
		if(x==0) printf("WRONG\n");
		else if(x==1) printf("REPEAT\n");
		else printf("OK\n");
	}
}
int main() {
	read();write();
	return 0;
}
