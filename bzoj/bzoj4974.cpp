#include<bits/stdc++.h>
using namespace std;
//首先有一个结论,pre[i]=i-next[i].所以这道题可以转化为已知nxt[]求原字符串
int n,nxt[100005],vis[26];
char s[100005];
/*
首先有个易证的常用结论：1~n的最短循环节长度等于n-next[n]，其中next为KMP算法中的next数组. 
那么我们可以从前往后扫一遍. 
当next不等于0时，由于next的定义为最长公共前后缀的长度，因此可以直接在前面的部分找到（s[next[i]]）。由于题目保证有解，因此无需验证其正确性. 
当next等于0时，考虑KMP算法求next的过程：对于上一个匹配位置，如果其下一个字符不等于当前字符，则当前匹配位置调整到其next的位置. 
如此循环直到下一个字符等于当前字符或者当前匹配位置为-1。然后next等于当前匹配位置+1. 
由于当前的next等于0，意味着上一个匹配位置的任意的next的下一个字符都不等于当前字符. 
此时只需要循环向前重复找next的过程，并把下一个位置的字符设为不可选择。由于要求字典序最小，所以当前字符即为可以选择的字符中字典序最小的字母. 
时间复杂度O(26n)
*/
int main(){
	scanf("%d", &n);int x;
	for(int i=1;i<=n;i++)
		scanf("%d", &x),nxt[i]=i-x;
	nxt[0]=-1,s[1]='a';
	for(int i=2;i<=n;i++){
		if(nxt[i]>0)s[i]=s[nxt[i]];//如果大于0，代表不是完全失配，给出的就是相等关系. 
		else {
			for(int j=nxt[i-1];j!=-1;j=nxt[j])vis[s[j+1]-'a']=i;
			for(int j=0;j<=25;j++)if(vis[j]!=i){s[i]=j+'a';break;}
		}
	}
	printf("%s", s+1);
	return 0;
}
