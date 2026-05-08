#include<bits/stdc++.h>
using namespace std;
bitset<100005> bit[26],rd;
char S[100005],T[100005];
int n,m,Q,k,q[100005],top,ans;
int main(){
	scanf("%s", S),n=strlen(S);
	for(int i=0;i<n;i++)
		bit[S[i]-'a'][i]=1;
	for(scanf("%d", &Q);Q--;){
		scanf("%d%s", &k, T);
		m=strlen(T),rd.set();
		for(int i=0;i<m;i++)
			rd&=bit[T[i]-'a']>>i;
		if((signed)rd.count()<k)puts("-1");
		else {
			top=0,ans=2147483647;
			for(int i=rd._Find_first();i<n;i=rd._Find_next(i))
				q[++top]=i;
			for(int i=1,up=top-k+1;i<=up;i++)
				ans=min(ans,q[i+k-1]-q[i]+m);
			printf("%d\n", ans);
		}
	}
	return 0;
}
