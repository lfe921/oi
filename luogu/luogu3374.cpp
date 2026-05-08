#include<iostream>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<algorithm>
using namespace std;
/*Ê÷×´Êý×é*/
int n,a[500001],c[500001];
int lowbit(int x){
	return x&-x;
} 
void add(int x,int val){
	while(x<=n){
		c[x]+=val;
		x+=lowbit(x);
	}
}
int sum(int x){
	int summ=0;
	while(x){
		summ+=c[x];
		x-=lowbit(x);
	}
	return summ;
}
int query(int f,int t){
	return sum(t)-sum(f-1);
}
int main(){
	int m;
	scanf("%d%d", &n, &m);
	for(int i=1;i<=n;i++){
		scanf("%d", &a[i]);
		add(i,a[i]);
	}
	for(int i=1;i<=m;i++){
		int l,r,pu;
		scanf("%d%d%d", &pu, &l, &r);
		if(pu==1) add(l,r);
		else cout<<query(l,r)<<endl;
	} 
	return 0;
}
