#include<bits/stdc++.h>
#define db double
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct seg_tree{
	db k,b;bool flag;
}s[200005];
db cross_x(db k1,db b1,db k2,db b2){return (b2-b1)/(k1-k2);}
void modify(int id,int l,int r,db k,db b){
	if(!s[id].flag)s[id].k=k,s[id].b=b,s[id].flag=1;else
	{
		db y1=s[id].k*(db)l+s[id].b,y2=k*(db)l+b,y3=s[id].k*(db)r+s[id].b,y4=k*(db)r+b;
		if(y1<=y2&&y3<=y4)s[id].k=k,s[id].b=b;
		else if(y1<=y2||y3<=y4){
			db x=cross_x(s[id].k,s[id].b,k,b),mid=(l+r)>>1;
			if(x<=mid)(y1<=y2)?modify(id<<1,l,mid,k,b):(void)(modify(id<<1,l,mid,s[id].k,s[id].b),s[id].k=k,s[id].b=b);
			else (y1<=y2)?(void)(modify(id<<1|1,mid+1,r,s[id].k,s[id].b),s[id].k=k,s[id].b=b):modify(id<<1|1,mid+1,r,k,b);
		}
	}
}
double query(int id,int l,int r,int po){
	db ret=0.00;if(s[id].flag)ret=max(ret,s[id].k*po+s[id].b);
	if(l==r)return ret;int mid=(l+r)>>1;
	if(mid>=po)return max(ret,query(id<<1,l,mid,po));
	else return max(ret,query(id<<1|1,mid+1,r,po));
}
char S[10];db k,b;
int main(){
	for(int T=read(),po;T--;){
		scanf("%s", S);
		if(S[0]=='P')scanf("%lf%lf", &b, &k),modify(1,1,50000,k,b-k);
		else po=read(),printf("%lld\n", (long long)(query(1,1,50000,po)/100.00));
	}
	return 0;
}
