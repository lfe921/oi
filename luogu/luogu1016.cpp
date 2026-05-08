#include<bits/stdc++.h>
#define rep(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
using namespace std;
double d1,c,d2,p,d[10],w[10],ans;
int n,nxt[7];
int main() {
	scanf("%lf%lf%lf%lf%d", &d1, &c, &d2, &p, &n);
	rep(i,1,n) scanf("%lf%lf", &d[i], &w[i]);
	w[0]=p,d[0]=0.0,d[n+1]=d1;
	rep(i,0,n) rep(j,i+1,n) if(w[j]<w[i]) 
		{nxt[i]=j;break;}
	int i=0;double cc=0.0;
	while(i!=n+1) {
		cout<<i<<" "<<w[i]<<" ";
			if(nxt[i]) {
			if((d[nxt[i]]-d[i])<=d2*c) {
				ans+=(min(d1-d[i],max(d[nxt[i]]-d[i],0.0))/d2-cc)*w[i];
				cc=0;i=nxt[i];
			} else {
				if((d[i+1]-d[i])<=d2*c) {
					ans+=max(0.0,min((d1-d[i])/d2-cc,max(c-cc,0.0)))*w[i];
					cc=c-(d[i+1]-d[i])/d2;
					i++;
				}
				else {
					cout<<"No Solution"<<endl;
					return 0;
				}
			}
		} else {
			if((d[i+1]-d[i])<=d2*c) {
				ans+=max(min((d1-d[i])/d2-cc,c-cc),0.0)*w[i];
				cc=c-(d[i+1]-d[i])/d2;
				i++;
			}
			else {
				cout<<"No Solution"<<endl;
				return 0;
			}
		}
		cout<<i<<" "<<ans<<endl;
	}
	printf("%.2lf\n", ans);
	return 0;
}
/*
475.6 11.9 27.4 14.98 6
102.0 9.99
220.0 13.29
256.3 14.79
275.0 10.29
277.6 11.29
381.8 10.09
*/
