#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
char a[1000005],b[1000005];
int next[1000005],la,lb,ans[10005],cnt;
void init_next(){
	int t1=0,t2=-1;next[0]=-1;
	while(t1<lb){
		//cout<<t1<<" "<<t2<<endl;
		if(t2==-1||b[t1]==b[t2]){
			//next[t1++]=t2;t2++;
			next[++t1]=++t2;
		}
		else t2=next[t2];
	}
}
void kmp(){
	int t1=0,t2=0;
	while(t1<la){
		while (t2!=0&&b[t2]!=a[t1]) t2=next[t2];
		t2++;t1++;
		if(t2==lb) printf("%d\n", t1-lb+1),t2=next[t2];
	}
}
int main(){
	scanf("%s", a);scanf("%s", b);
	la=strlen(a),lb=strlen(b);//cout<<la<<lb<<endl;
	init_next();kmp();
	rep(i,1,lb)printf("%d ", next[i]);
	return 0;
}
/*
ABABABC
ABA
*/
