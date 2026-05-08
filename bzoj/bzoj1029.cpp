#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
    for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n;
struct node{
    int x,y;
}a[150005];
bool cmp(node A,node B){
	return A.y==B.y?A.x<B.x:A.y<B.y;
}
priority_queue<int> q;
int main() {
    n=read();
    for(int i=1;i<=n;i++)a[i].x=read(),a[i].y=read();
    sort(a+1,a+1+n,cmp);
    long long ans=0,sum=0;
    for(int i=1;i<=n;i++){
        if(a[i].x+sum<=a[i].y)q.push(a[i].x),ans++,sum+=a[i].x;
        else if(!q.empty()&&q.top()>a[i].x)
            {sum=sum-q.top()+a[i].x;q.pop();q.push(a[i].x);}
    }
    printf("%lld\n", ans);
    return 0;
}
