https://leetcode.cn/problems/decode-ways/
class Solution {   //1 记忆化搜索
public:    
    vector<int> dp;
    int numDecodings(string s) {
        int n = s.length();
        dp.resize(n , -1);
    return f(s, 0 , n);

    }
    int f(string s , int st , int ed )
    {
        if(st == ed ) return 1;
        if(dp[st] != -1) return dp[st];
        int ans = 0 ;
        if(s[st] == '0') ans =0 ;
        else {
            ans = f(s , st + 1 , ed);
            if(st + 1 < ed && (s[st]-'0')*10 + s[st+1]-'0' <= 26) ans += f(s , st + 2 ,ed);
        }
        dp[st] = ans;
        return ans ;
    }
};

class Solution{
public:    //2 迭代算法
    int numDecodings(string s) {
        int n = s.length();
        int dp[101] = {0};
        dp[n] = 1 ;
        for(int i = n - 1 ; i >= 0 ; i--)
        {
            if(s[i] == '0') dp[i] = 0 ;
            else {
                dp[i] = dp[i + 1];
                if(i + 2 <= n && (s[i]-'0')*10 + s[i+1]-'0' <= 26)
                dp[i] = dp[i+1] + dp[i+2];
            }
        }
        return dp[0];

    }

};



https://leetcode.cn/problems/decode-ways-ii/   含有‘*’ 的解码方法问题
class Solution {
public:
    int numDecodings(string s) {
        const int mod = 1e9 + 7;
        int n = s.length();
        const int N = 1e5 + 6;
        long long dp[N] = {0};
        dp[n] = 1;
        for(int i = n - 1 ; i >= 0 ; i--)
        {
            if(s[i] == '0') dp[i] = 0 ;
            else {
                if(s[i] == '*') dp[i] = 9 * dp[i+1]% mod;
                else dp[i] = dp[i + 1];
                if(i + 1 < n)
                {
                    if(s[i] !='*' && s[i+1] != '*')
                    {
                        if((s[i] - '0')* 10 + s[i+1] -'0' <= 26 ) dp[i] += dp[i+2];
                    }
                    else if(s[i] !='*' && s[i+1] == '*') 
                    {
                        if(s[i] <='1' ) dp[i] += 9 * dp[i+2];
                        else if(s[i] == '2') dp[i] += 6*dp[i+2]; 
                    }
                    else if(s[i] =='*' && s[i+1] != '*') 
                    {
                        if(s[i+1] <= '6') dp[i] += 2 * dp[i+2];
                        else dp[i] += dp[i+2];
                    }
                    else if(s[i] =='*' && s[i+1] == '*') 
                    {
                        dp[i]+= 15 * dp[i +2 ];
                    }
                }
            }
            dp[i] = dp[i] % mod;
        }
    return (int)dp[0];

    }
};


https://leetcode.cn/problems/unique-substrings-in-wraparound-string/
class Solution {
public:
    int findSubstringInWraproundString(string s) {
        int n = s.length();
        int dp[26] = {0};
        dp[s[0] - 97] = 1;
        int len = 1 ;
        for(int i = 1 ;  i < n ; i ++)
        {
            // if((s[i-1] =='z' && s[i]=='a') || s[i-1] +1 == s[i])
            if((s[i] - s[i-1] + 26 )% 26 == 1 )  //更快
            {
                len++;
            } 
            else len = 1 ;
            dp[s[i] - 97] = max(dp[s[i]-97] , len);
        }
        int ans = 0 ;
        for(int i = 0 ; i < 26 ; i++)
        {
            ans += dp[i];
        }
        return ans ;
    }
};

https://leetcode.cn/problems/distinct-subsequences-ii/
class Solution {
public:
    int distinctSubseqII(string s) {
        int mod = 1e9 + 7;
        int n = s.length();
        int dp[26] = {0};
        int newstr;
        int all = 1 ;
        for(const char x : s)
        {
            newstr = (all - dp[x-97] + mod) % mod;
            dp[x-97] = (dp[x-97]+ newstr) %mod;
            all = (all + newstr)%mod;
        }
        return (all + mod - 1) %mod;
    }
};




