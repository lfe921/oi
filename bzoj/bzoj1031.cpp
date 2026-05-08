#include<iostream>
#include<cstdio>
#include<cstring>
#define N 200001
using namespace std;
char ch[N];
int a[N],n,k;
int v[N],sa[2][N],rank[2][N];
void ini() {
	scanf("%s",ch+1);
	n=strlen(ch+1);
	for(int i=1; i<=n; ++i) {
		a[i]=int(ch[i]);
		a[i+n]=a[i];
		ch[i+n]=ch[i];
	}
	n<<=1;
}
void calsa(int sa[N],int rank[N],int SA[N],int Rank[N]) {
	for(int i=1; i<=n; ++i)v[rank[sa[i]]]=i;
	for(int i=n; i>=1; --i)
		if(sa[i]>k)
			SA[v[rank[sa[i]-k]]--]=sa[i]-k;
	for(int i=n-k+1; i<=n; ++i)
		SA[v[rank[i]]--]=i;
	for(int i=1; i<=n; ++i)
		Rank[SA[i]]=Rank[SA[i-1]]+(rank[SA[i-1]]!=rank[SA[i]]||rank[SA[i-1]+k]!=rank[SA[i]+k]);
}
void work() {
	int p=0,q=1;
	for(int i=1; i<=n; ++i)v[a[i]]++;
	for(int i=1; i<=256; ++i)v[i]+=v[i-1];
	for(int i=1; i<=n; ++i)
		sa[p][v[a[i]]--]=i;
	for(int i=1; i<=n; ++i)
		rank[p][sa[p][i]]=rank[p][sa[p][i-1]]+(a[sa[p][i]]!=a[sa[p][i-1]]);
	k=1;
	while(k<n) {
		calsa(sa[p],rank[p],sa[q],rank[q]);
		p^=1;
		q^=1;
		k<<=1;
	}
	for(int i=1; i<=n; ++i) {
		if(sa[p][i]<=n/2)
			printf("%c",ch[sa[p][i]+n/2-1]);
	}
}
int main() {
	ini();
	work();
	return 0;
}
/*#include<bits/stdc++.h>
using namespace std;
struct node{
	char c,lst;
}a[100005];
bool cmp(node A,node B){return A.c<B.c;}
int main(){
	char ch[100005];
	scanf("%s", ch);int n=strlen(ch);
	for(int i=2;i<=n;i++){
		a[i].c=ch[i-1];a[i].lst=ch[i-2];
	}a[1].lst=a[n].c;a[1].c=ch[0];
	sort(a+1,a+1+n,cmp);
	for(int i=1;i<=n;i++){
		printf("%c", a[i].lst);
	}
	return 0;
}*/
