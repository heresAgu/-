https://leetcode.cn/problems/longest-common-subsequence/
class Solution {
public:
    int dp[1001][1001];
    int longestCommonSubsequence(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();
        for(int len1 = 1 ; len1<= n1 ; len1++)
        {
            for(int len2 = 1 ; len2 <= n2 ; len2++)
            {
                if(text1[len1 -1] == text2[len2 - 1] ) dp[len1][len2] = dp[len1-1][len2-1] +1;
                else dp[len1][len2] = max(dp[len1 - 1][len2],dp[len1][len2-1]);
            }
        }
        return dp[n1][n2];
    }
};
https://leetcode.cn/problems/longest-palindromic-subsequence/  
// 516. 最长回文子序列
class Solution {
public:
    int dp[1000][1000];
    int longestPalindromeSubseq(string s) {
        int n = s.length();
        // return f(s , 0 , n-1);
        for(int i = n-1 ; i>=0 ; i --)
        {
            for(int j = i ;  j < n ; j++)
            {
                if(i == j) dp[i][j] = 1 ;
                else if(i + 1 == j ) dp[i][j] = s[i]== s[j]? 2 :1 ;
                else if(s[i] == s[j] ) dp[i][j] = dp[i+1][j-1] + 2;
                else dp[i][j] = max(dp[i+1][j] , dp[i][j-1]);
            }

        }
        return dp[0][n-1];
    }
    // int f(string s , int l , int r )    不难发现 递归+记忆化的方式爆空间了
    // {
    //     int ans ;
    //     if(dp[l][r] != 0 ) return dp[l][r];
    //     if(l == r ) ans = 1 ;
    //     else if(l + 1 == r) ans =  s[l]==s[r]? 2 : 1 ;
    //     else if(s[l] ==  s[r] ) ans = f(s, l + 1 , r - 1 ) + 2;
    //     else ans = max(f(s , l+ 1 , r) ,f(s , l , r-1));
    //     dp[l][r] = ans ;
    //     return ans;
    // }

};

