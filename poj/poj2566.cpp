#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int n,k,a[100005]={0},h;
struct Sum {
	int s,pos;
} sum[100005];
bool cmp(Sum A,Sum B) {
	//if(A.s!=B.s)
	return A.s<B.s;
	//else return A.pos>B.pos;
}
int main() {
	while (scanf("%d%d",&n,&h)!=EOF) {
		sum[0].s=sum[0].pos=0;
		int all=0;
		for(int i=1; i<=n; i++) {
			scanf("%d", &a[i]);
			sum[i].pos=i;
			all+=a[i];
			sum[i].s=all;
		}
		sort(sum,sum+1+n,cmp);
		//for(int i=1;i<=n;i++)cout<<sum[i].s<<endl;
		for(int i=1; i<=h; i++) {
			scanf("%d", &k);
			int minn=2147483640;
			int s=0,t=1,ans,l,r;
			while(t<=n&&minn) {
				int tot=sum[t].s-sum[s].s;
				if(abs(tot-k)<=minn) {
					minn=abs(tot-k);
					ans=tot;
					l=sum[s].pos;
					r=sum[t].pos;
					//cout<<ans<<l<<r<<endl;
				}
				if(tot<k)t++;
				if(tot>k)s++;
				if(s==t)t++;
			}
			if(l>r)swap(l,r);
			printf("%d %d %d\n", ans, l+1, r);
		}
	}
	return 0;
}
