#include<bits/stdc++.h>
#define MP make_pair
using namespace std;
int n,sum1,sum2,sum3,ans;
char s[400005];
map<pair<int,int>,int > mp;
pair<int,int> tmp;
int main(){
	scanf("%d%s", &n, s+1);
	mp[MP(0,0)]=0;
	for(int i=1;i<=n;i++){
		if(s[i]=='J')sum1++;else
		if(s[i]=='O')sum2++;else
		sum3++;tmp=MP(sum1-sum2,sum2-sum3);
		if(mp.find(tmp)!=mp.end())ans=max(ans,i-mp[tmp]);
		else mp[tmp]=i;
	}
	printf("%d\n", ans);
	return 0;
}
