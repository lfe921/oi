#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n1,n2,nxt[200005],bcf,extend[200005],ans1,ans2,ans3;
char t[100005],s[200005];
namespace KMP{
	void getnxt(){
		for(int i=0,j=nxt[0]=-1;i<n2;){
			if(j==-1||t[i]==t[j])nxt[++i]=++j;
			else j=nxt[j];
		}
		bcf=n2-nxt[n2];//不重复出现. 
	}
}
namespace exKMP{
	//next[i]: T[i..m-1] 与 T[0..m-1]的最长公共前缀
	//ex[i]: t[i..n2-1] 与 T[0..m-1]的最长公共前缀
	void getnxt(){
		nxt[0]=n2;int a=0,po,len;
		while(a<n2-1&&t[a]==t[a+1])a++;
		nxt[1]=a,a=1;
		for(int k=2;k<n2;k++){
			po=a+nxt[a]-1,len=nxt[k-a];
			if(k-1+len>=po){
				nxt[k]=max(0,po-k+1);
				while(nxt[k]+k<n2&&t[k+nxt[k]]==t[nxt[k]])
					nxt[k]++;a=k;
			}
			else nxt[k]=len;
		}
	}
	void getex(){
		getnxt();
		int n=n1>n2?n2:n1,a=0;
		for(;a<n&&s[a]==t[a];a++);
		extend[0]=a,a=0;
		for(int k=1;k<n1;k++){
			int po=a+extend[a]-1,len=nxt[k-a];
			if(k-1+len>=po){
				int j=max(0,po-k+1);
				while(k+j<n1&&j<n2&&s[k+j]==t[j])
					j++;extend[k]=j,a=k;
			}
			else extend[k]=len;
		}
	}
	void debug(){
		cout<<"debug_"<<bcf<<": \n";
		for(int i=0;i<n2;i++)cout<<nxt[i]<<" ";cout<<endl;
		for(int i=0;i<n1;i++)cout<<extend[i]<<" ";cout<<endl;
	}
}
using namespace exKMP;
int main() {
	for(int T=read(),cas=1;cas<=T;cas++){
		scanf("%s", t),n2=strlen(t),n1=n2<<1;
		for(int i=0;i<n2;i++)s[i]=s[i+n2]=t[i];
		KMP::getnxt();getex();//debug();
		if(n2%bcf!=0)bcf=n2;ans1=ans2=ans3=0;
		for(int i=0;i<bcf;i++){
			if(extend[i]>=n2)ans2++;
			else if(s[extend[i]]>s[i+extend[i]])ans1++;
			else if(s[extend[i]]<s[i+extend[i]])ans3++;
		}
		printf("Case %d: %d %d %d\n", cas, ans1, ans2, ans3);
	}
	return 0;
}
