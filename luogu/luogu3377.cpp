#include <cstdio>
#include<algorithm>
#define foor(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
using namespace std;
int inline read() {
	int x=0,f=1; char ch=getchar();
	while(ch<'0'||ch>'9') {if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int ch[100005][2];//0是左儿子，1是右儿子 
int val[100005];//记录值
int dis[100005];//距离表示这个节点到它子树里面最近的叶子节点的距离。叶子节点距离为0
int fa[100005];//father
int merge(int x,int y){//合并 
	if(x==0||y==0)return x+y;
	if(val[x]>val[y]||(val[x]==val[y]&&x>y))
		swap(x,y);
	ch[x][1]=merge(ch[x][1],y);
	fa[ch[x][1]]=x;
	if(dis[ch[x][0]]<dis[ch[x][1]])
		swap(ch[x][0],ch[x][1]);
	dis[x]=dis[ch[x][1]]+1;
	return x;
}
int getgen(int x){//找根 
	while(fa[x]!=0)x=fa[x];
	return x;
}
void pop(int x){//删除节点 
	val[x]=-1;
	fa[ch[x][0]]=fa[ch[x][1]]=0;
	merge(ch[x][0],ch[x][1]);
}
int main(){
	int n=read(),m=read();
	dis[0]=-1;
	foor(i,1,n)val[i]=read();
	foor(i,1,m){
		int caozuo=read();
		if(caozuo==1){
			int x=read(),y=read();
			if(val[x]==-1||val[y]==-1)
				continue;
			else if(x==y) continue;
			merge(getgen(x),getgen(y));
		}
		else {
			int x=read();
			if(val[x]==-1)printf("-1\n");
			else {
				printf("%d\n", val[getgen(x)]);
				pop(getgen(x));
			}
		}
	}
	return 0;
}
