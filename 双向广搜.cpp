https://www.luogu.com.cn/problem/P4799#ide   
#include<bits/stdc++.h>
using namespace std;
using ll = long long ;
const int MAXN = 41;
ll pric[MAXN];
vector<ll> lans ;
vector<ll> rans ;
int n ;
ll m ;  //背包容量
ll ans ;
void f(int st , int ed , ll cur , vector<ll> &ans )
{
    if(cur > m) return ;
    //剩下cur<m 的情况
    if(st == ed ) {
        ans.push_back(cur);
        }
    
    else
    {
        f(st+ 1 , ed , cur , ans);   //递归

        f(st+1 , ed ,cur+ pric[st] ,ans);
        
    }
    return;
}
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) ,cout.tie(0);
    
    cin>> n >> m ;
    for(int i = 0 ; i < n ; i++)
    {
        cin >> pric[i];
    }
    f(0 , n/2 , 0 , lans);
    f(n/2 , n , 0 , rans);
    int llen = lans.size();
    int rlen = rans.size();
    // cout << llen <<" "<< rlen<<"\n";
    sort(lans.begin() , lans.end() );
    sort(rans.begin() ,rans.end());


    for(int i = 0  , j = rlen-1; i < llen && j >= 0  ; i++)
    {
        while(lans[i] + rans[j] > m) j--;
        ans += j + 1;
    }
    cout<<ans<<"\n";
    return 0 ;
}


https://leetcode.cn/problems/word-ladder/    bfs优化 用双向广搜
class Solution {
public:
    // int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    //     unordered_set<string> dict(wordList.begin() ,wordList.end());
    //     if(dict.find(endWord) == dict.end() || beginWord.size() != endWord.size()) return 0;
    //     int n = beginWord.size();
    //     queue<string> que;
    //     unordered_set<string> visited;
    //     que.push(beginWord);
    //     visited.insert(beginWord);
    //     int level = 1;
    //     while(!que.empty())
    //     {
    //         int levelsize = que.size();
    //         for(int k = 0 ; k < levelsize ; k++)
    //         {
    //             string cur = move(que.front());
    //             que.pop();
    //             if(cur == endWord) return level;
    //             for(int i = 0 ; i < n ; i++)
    //             {
    //                 char ori = cur[i];
    //                 for(char c = 'a' ; c <= 'z' ; c++)
    //                 {
    //                     if(c != ori ) 
    //                     {
    //                         cur[i] = c;
                            
    //                         if(!visited.count(cur) && dict.count(cur) ) 
    //                         {
    //                             visited.insert(cur);
    //                             dict.erase(cur);
    //                             que.push(cur);
    //                         }
    //                     } 
    //                 }
    //                 cur[i] = ori;
    //             }
    //         }
    //         level ++;
    //     }
    //     return 0;
    // }
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin() ,wordList.end());
        if(beginWord.size() != endWord.size() || !dict.count(endWord)) return 0;
        unordered_set<string> beginset , endset;
        int n = beginWord.size();
        beginset.insert(beginWord);
        endset.insert(endWord);
        dict.erase(beginWord);    //注意到一定要去掉beginword和endword  不然算重
        dict.erase(endWord);
        int ans = 2 ;
        while(!beginset.empty() && !endset.empty())
        {
            if(beginset.size() > endset.size()) swap(beginset, endset);
            unordered_set<string> nextset;
            for(const string &word : beginset )
            {
                string cur = word;
                for(int i = 0 ; i < n ; i++)
                {
                    char ori = cur[i];
                    for(char c = 'a' ; c <= 'z' ;c++)
                    {
                        if(c == ori ) continue;
                        cur[i] = c;
                        if(endset.count(cur)) return ans;
                        
                        if(dict.count(cur))
                        {
                            dict.erase(cur);
                            nextset.insert(cur);
                        }
                        
                    }
                    cur[i] = ori;
                }
            }
            ans ++;
            beginset = nextset;
            

        } 

    
    return 0 ;
    }
};



https://leetcode.cn/problems/closest-subsequence-sum/
class Solution {
public:
vector<int> lsum;
vector<int> rsum;
    int minAbsDifference(vector<int>& nums, int goal) {
        int n = nums.size();
        int Max = 0 , Min = 0 ;  //剪枝
        for(int i = 0 ; i < n ; i++)
        {
            if(nums[i] > 0) Max += nums[i];
            else Min+= nums[i];
        }
        if(Max <= goal ) return goal - Max;
        if(Min >= goal ) return Min - goal;

        f(0 , n/2 , 0 , lsum , nums);//遍历 ： 起点 终点 累加和 放入数组 原始数组
        f(n/2 , n , 0 , rsum , nums);

        sort(lsum.begin() , lsum.end());   //排序
        sort(rsum.begin() , rsum.end());

        int llen = lsum.size();
        int rlen = rsum.size();

        int ans = 1e9;
        for(int i = 0 , j = rlen - 1 ; i < llen ; i++)   //双指针求和
        {
            // if(j == 0  ) {
            //     ans = min(ans , abs(lsum[i] + rsum[j] -goal ) );
            //     continue;
			// 	}
            
            while(j> 0  && abs(lsum[i] + rsum[j -1 ] - goal ) <= abs(lsum[i] + rsum[j ] - goal ))
            {
                j--;
            }
            ans = min(ans , abs(lsum[i] + rsum[j] -goal ) );
        }

        return ans;
    }

    void f(int st ,int ed , int cur , vector<int> &ans , vector<int> &nums)  //dfs
    {
        if(st == ed) {
            ans.push_back(cur);
        }
        else {
            f(st +1 , ed , cur , ans , nums);
            f(st + 1 ,ed , cur + nums[st] , ans , nums);
        }
        return ;

    }
};