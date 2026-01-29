/*
给定一个 可能含有重复值的数组 arr
找到每一个 i 位置左边和右边离 i 位置最近且值比 arr[i] 小的位置
返回所有位置相应的信息
*/
#include <bits/stdc++.h>
#include <iostream>
using namespace std;
using ll = long long ;
const int N = 1e6 + 7;
vector<int> arr;
vector<int> stk;
int ans[N][2];
int n  , r ;
int main() {
    ios::sync_with_stdio(0) ,cin.tie(0) ,cout.tie(0);
    arr.resize(N);
    stk.resize(N);
    // ans.resize(n, vector<int>(2, -1));
    cin>> n ;
    //读入
    for(int i = 0 ; i < n ; i ++)
    {
        cin>> arr[i];

    }
    //进栈
    stk[0] = 0;
    r = 1;
    int cur ;
    for(int i = 1 ; i < n ; i++)
    {   
        while(r > 0 && arr[i] <= arr[stk[r- 1]])
        {
            cur = stk[--r];   //记录cur位置的ans
            ans[cur][0] = r > 0? stk[r-1]  : -1;
            ans[cur][1] = i; 
           
        }
        stk[r++] =  i;
    }

    //清算
    while(r >0)
    {
        if(r == 1) {
            ans[stk[r-1]][1] = -1;
            ans[stk[r-1]][0] = -1;
            r = 0;
        }
        else {
            ans[stk[r-1]][1] = -1;
            ans[stk[r-1]][0] = stk[r-2];
            r--;
        }

    }
    // while (r > 0) {
    //     cur = stk[--r];
    //     ans[cur][1] = -1;  // 右边没有更小的
    //     ans[cur][0] = (r > 0) ? stk[r - 1] : -1;  // 左边第一个更小的
    // }
    //修正
    for(int i = n -2 ; i>= 0 ; i--)
    {
        if(ans[i][1] != -1 && arr[ans[i][1]] == arr[i])   //ans[i][1] 指的是小于的i的最近右侧的下标   
        ans[i][1] = ans[ans[i][1]][1];
    }

    for(int i = 0 ; i < n ; i++)
    {
        cout<<ans[i][0]<<" "<<ans[i][1]<<"\n";

    }
    return 0;


    
}
/*
7
3 4 1 5 6 2 7

*/






