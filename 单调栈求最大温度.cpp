//https://leetcode.cn/problems/daily-temperatures/description/
#include<bits/stdc++.h>
using namespace std;
using ll = long long ;
vector<int> arr;
vector<int> stk;
vector<int> ans;
const int N = 1e5 + 6;
int main()
{   
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    int n ;
    cin>> n ;
    for(int i = 0 ; i < n ; i++)
    {
        cin>> arr[n];
    }
    arr.resize(n);
    stk.resize(n);
    int r = 0 ;
    int cur ;
    //入栈
        for(int i = 0 ; i < n ; i ++)
        {
            while( r >0 &&arr[stk[r-1]] < arr[i])
            {
                cur = stk[--r];
                ans[cur] = i - cur;
            }
            stk[r++] = i;
        }
    // 无需清算 默认为零    
    for(int i = 0 ; i < n ; i ++)
    {
        cout<< ans[i] <<" ";
    }
    cout<<"\n";
    return 0 ;

    
}