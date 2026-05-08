//https://blog.csdn.net/ruoruo_cheng/article/details/54585851
//https://blog.csdn.net/qq_34637390/article/details/51313126

/*
待求的式子：ans=∑i=lr∑j=irminA[i..j]

令j=1, 2, …, N，对于每个点i≤j，动态维护j时刻的值：vali(j)=minA[i..j]

则：ans=∑i=lr∑j=irvali(j)

问题转化为求[l, r]内所有点截止r时刻的历史版本和。
至此，我们设计出这样一个算法：
1. 离线，将询问按照右端点排序。
2. 用单调栈求以每个点作为最小值的区间的左端点。
3. 从左到右扫描整个序列，用线段树维护左边所有点的val及val的历史版本和；如果有询问的右端点等于当前指针，回答。
4. 输出答案。
新加入一个数只会影响包含它的一个连续区间内的val，这为我们提供了便利。
用线段树维护是难点。
询问的是区间内所有点历史版本和之和，记为his。修改，改的是val，记区间val之和为sum。不妨把修改val和更新历史版本分为两步：modify和new_version.
这两个操作都得打标记，怎样更新信息和合并标记呢？
观察到这两个操作只涉及加和乘，不涉及取max之类的。记区间长度为len，新的值为v。那么，对于modify：
sum' = v*len
对于new_version：
his' = sum + his
不妨写成矩阵乘法形式：[lensumhis][1ac0bd001]=[len′sum′his′]

modify的参数为a=v，b=c=d=0，new_version的参数为a=b=c=0，d=1，单位元为a=c=d=0，b=1。
his的更新用到sum，这个sum是变换前的sum。
由于矩阵乘法有结合律，标记的合并是很简便的。
几种标记的c均等于0，为什么还要维护？为什么第一列和第三行就不用维护？
显然第一列是不变的，因为它对应区间长度。第三行的意义是取第三行作为新的第三行（第一列也可以这样分析）。c是行向量1和列向量3的内积，是会变的。
实现的时候可以把tag写成一个类，非常清爽~
这道题带来两个收获：
1. 把和式写成区间查询的形式，看看我们该维护什么。
2. 可以把信息叠加到一个点上，看作一个个历史版本。就像可持久化线段树求区间第k大，把前缀区间的信息依次加入，看作一棵线段树在不同时刻的形态。
3. 在线段树等数据结构上打lazy tag，根本含义是，子树（不包括根）依次执行这些操作得到“实时”信息。如果标记易于合并，并且结合标记能快速计算出信息，即可放心使用。标记的合并就是运算的复合，它不一定是一个数，还可以是矩阵、函数——一切能表示“变换”的东西。
*/
#include<bits/stdc++.h>
#define MAXN 100005
using namespace std;
int size;
void _read(int &x){
    char ch=getchar(); bool flag=false; x=0;
    while(ch<'0' || ch>'9'){if(ch=='-')flag=true; ch=getchar();}
    while(ch>='0' && ch<='9'){x=x*10+ch-'0'; ch=getchar();} if(flag)x=-x; return ;
}
struct q{
    int a,b,id;
}Q[MAXN];
int N,M,A[MAXN];
bool cmp(q x,q y){return x.b<y.b;}
struct node{
    long long a,b,c,d;
    void clear(){a=1; b=c=d=0;}
    node friend operator + (node x,node y){
        return (node){x.a*y.a,y.b+x.b*y.a,x.c+y.c*x.a,x.d+y.d+x.b*y.c};
    }
}w[2*MAXN];
int np,rt,chi[2*MAXN][2];
long long val[2*MAXN],sum[2*MAXN];
void build(int &now,int L,int R){
    now=++np; val[now]=sum[now]=0; w[now].clear();
    if(L==R) return ;
    int m=(L+R)>>1;
    build(chi[now][0],L,m); build(chi[now][1],m+1,R);
}
void add(int now,int L,int R,node p){
    long long len=R-L+1;
    sum[now]+=p.c*val[now]+p.d*len;
    val[now]=p.a*val[now]+p.b*len;
    w[now]=w[now]+p;
}
void push_down(int now,int L,int R){
    int m=(L+R)>>1;
    node t=w[now];
    if(t.a!=1||t.b||t.c||t.d){
        add(chi[now][0],L,m,t); add(chi[now][1],m+1,R,t);
        w[now].clear();
    }
}
node tmp;
void update(int now,int L,int R,int x,int y){
    if(x<=L && R<=y){add(now,L,R,tmp);return ;}
    int m=(L+R)>>1;push_down(now,L,R);
    if(x<=m)update(chi[now][0],L,m,x,y);
    if(y>m)update(chi[now][1],m+1,R,x,y);
    sum[now]=sum[chi[now][0]]+sum[chi[now][1]]; val[now]=val[chi[now][0]]+val[chi[now][1]]; return ;
}
long long query(int now,int L,int R,int x,int y){
    if(x<=L && R<=y)return sum[now];
    int m=(L+R)>>1;push_down(now,L,R);    
    if(y<=m) return query(chi[now][0],L,m,x,y);
    else if(x>m)return query(chi[now][1],m+1,R,x,y);
    else return query(chi[now][0],L,m,x,y)+query(chi[now][1],m+1,R,x,y);
}
int st[MAXN],top;
long long ans[MAXN];
char s[55];int cct;
int main(){
    _read(N); _read(M);
    for(int i=1;i<=N;i++)_read(A[i]);
    for(int i=1;i<=M;i++){_read(Q[i].a); _read(Q[i].b);Q[i].id=i;}
    sort(Q+1,Q+1+M,cmp);
    
    build(rt,1,N);
    top=0;int j=1;
    for(int i=1;i<=N;i++){//单调栈.  
        while(top&& A[st[top]]>=A[i])top--;
        tmp=(node){0,A[i],0,0}; update(rt,1,N,st[top]+1,i);
        add(1,1,N,(node){1,0,1,0}); st[++top]=i; 
        while(j<=M && Q[j].b==i) {ans[Q[j].id]=query(rt,1,N,Q[j].a,Q[j].b);j++;}
    }
    for(int i=1;i<=M;i++)printf("%lld\n", ans[i]);
    return 0;
}
