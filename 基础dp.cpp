https://leetcode.cn/problems/minimum-cost-for-tickets/
class Solution {
public:
        int dp[365];
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int n = days.size();
        int duration[] = {1 , 7 , 30};

        memset(dp , 0 , sizeof(dp));
        return f(0 , days , costs , duration);
    }
    int f(int i , vector<int> &days , vector<int> &costs , int *duration)   //其中i为期待你days的下标
    {
        if(i >= days.size()) return 0;
        if(dp[i] != 0) return dp[i];
        int ans = INT_MAX;
        for(int k = 0 , j = i ; k < 3 ; k++)
        {
            while( j < days.size() && duration[k] + days[i] > days[j])
            {
                j ++ ;
            }
            ans = min(ans , costs[k] + f(j , days , costs , duration));
            dp[i] = ans; 
        }
        return ans ;
    }
};