//´ò±í³ÌÐò.  
#include <cstdio>
#include <cmath>

using namespace std;
const int sz = 100000;
const int N = 3e8;

int s[18005];

bool check(int x) {
    int i, j = (int) sqrt(x) + 1;
    for (i = 2; s[i] <= x; ++i)
        if (x % i == 0) return 0;
    for (i = 1; s[i] < x; ++i) {
        for (; s[i] + s[j] > x; --j);
        if (s[i] + s[j] == x) return 1;
    }
    return 0;
}

int main() {
    int i, cnt = 0;
    printf("const int t[] = {0");
    for (i = 1; i <= 18000; ++i)
        s[i] = i * i;
    for (i = 1; i <= N; ++i) {
        if (check(i)) ++cnt;
        if (i % sz == 0) printf(", %d", cnt);
    }
    return 0;
}
