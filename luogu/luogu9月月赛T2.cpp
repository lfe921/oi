#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;
long long AND, OR, SUM, TMP;
long long a, b, c;
int main() {
	while (scanf("%lld%lld%lld", &AND, &OR, &SUM) == 3) {
		TMP = max(max(AND, OR), SUM);
		a = b = c = 0;
		for (long long d = 0, p = 1; ; p <<= 1) {
			if (AND & p) { // 3 '1's
				a |= p;
				b |= p;
				c |= p;
				d = ((d >> 1) + (d & 1) + 1);
			} 
			else if (!(OR & p)) { // 3 '0's
				d = d >> 1;
			} 
			else if (((SUM & p) != 0) == (d & 1)) { // 2 '1's 1 '0'
				b |= p;
				c |= p;
				d = ((d >> 1) + 1);
			} 
			else { // 1 '1' 2 '0's
				c |= p;
				d = ((d >> 1) + (d & 1));
			}
			if(p >= TMP)
				break;
		}
		printf("%lld %lld %lld\n", a, b, c);
	}
	return 0;
}
