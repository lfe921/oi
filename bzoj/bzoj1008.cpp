#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
/*
不能越狱（相邻两个房间的人的宗教信仰不同）的方案为：M*(M-1)^(N-1)，
第一个监狱里的犯人可以有M个宗教选择，
第二个监狱里的犯人可以有M-1中选择(保证和第一个监狱里的犯人不重复即可)，
同理，第三个监狱的犯人只需和第二个监狱里的不一样，也是M-1个选择，，，，
以此类推，共N个监狱，除第一个监狱有M个选择，其余N-1个监狱只有M-1中选择，所以M*(M-1)^(N-1)
于是最终的答案： [M^N-M*(M-1)^(N-1)]%100003
*/
const int mod=100003;
long long m,n;
long long ans;
long long poww(long long a,long long b) {
	long long base=a;
	long long ans1=1;
	while(b!=0) {
		if(b&1!=0) {
			ans1=ans1*base;
			ans1=ans1%mod;
		}
		base=base*base;
		base=base%mod;
		b=b>>1;
	}
	return ans1%mod;
}
int main() {
	cin>>m>>n;
	ans=(poww(m,n)+mod-(m*poww(m-1,n-1))%mod)%mod;
	cout<<ans;
	return 0;
}
