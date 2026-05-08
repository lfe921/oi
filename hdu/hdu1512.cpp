#include <iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N = 100005;
int m,n;
int set[N];
struct node {
	int l,r,dis,key;
} tree[N];
int find(int a) {
	int root = a;
	while(root != set[root])
		root = set[root];
	int parent = set[a];
	while(parent != root) { //路径压缩
		set[a] = root;
		a = parent;
		parent = set[a];
	}
	return root;
}
int merge(int a,int b) {
	if(!a)
		return b;
	if(!b)
		return a;
	if(tree[a].key < tree[b].key)//大堆
		swap(a,b);
	tree[a].r = merge(tree[a].r,b);
	set[tree[a].r] = a;//并查
	if(tree[tree[a].l].dis < tree[tree[a].r].dis)
		swap(tree[a].l,tree[a].r);
	if(tree[a].r)
		tree[a].dis = tree[tree[a].r].dis + 1;
	else
		tree[a].dis = 0;
	return a;
}
int pop(int a) {
	int l = tree[a].l;
	int r = tree[a].r;
	set[l] = l;//因为要暂时删掉根，所以左右子树先作为根
	set[r] = r;
	tree[a].l = tree[a].r = tree[a].dis = 0;
	return merge(l,r);
}
int nextint() {
	char c;
	int ret = 0;
	while((c = getchar()) > '9' || c < '0')
		;
	ret = c - '0';
	while((c = getchar()) >= '0' && c <= '9')
		ret = ret * 10 + c - '0';
	return ret;
}
void print(int a) {
	if(!a)
		return;
	print(a/10);
	putchar(a%10 + '0');
}
int main() {
	int a,b,i;
	while(~scanf("%d",&n)) {
		for(i = 1; i <= n; i ++) {
			//scanf("%d",&tree[i].key);
			tree[i].key = nextint();
			set[i] = i;
			tree[i].l = tree[i].r = tree[i].dis = 0;
		}
		// scanf("%d",&m);
		m = nextint();
		while(m --) {
			//scanf("%d%d",&a,&b);
			a = nextint();
			b = nextint();
			int ra = find(a);
			int rb = find(b);
			//printf("%d  %d\n",ra,rb);
			if(ra == rb)
				printf("-1\n");
			else {
				int rra = pop(ra);//ra左右子树合并
				tree[ra].key /= 2;
				ra = merge(rra,ra);//重新插入ra 找到合适的位置
				int rrb = pop(rb);
				tree[rb].key /= 2;
				rb = merge(rrb,rb);
				print(tree[merge(ra,rb)].key);
				putchar(10);
				//printf("%d\n",tree[merge(ra,rb)].key);
			}
		}
	}
	return 0;
}
