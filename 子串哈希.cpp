// #include<bits/stdc++.h>
// using namespace std;
// using ll = long long ;
// using ull = unsigned long long ;
// const int MAXN = 1e4 + 6;
// const int base = 499;



//     int strStr(string haystack, string needle) {
//         ull pow[MAXN];
//         ull hashh[MAXN];
//         int n = haystack.size();
//         int n1 = needle.size();
//         if(n < n1 ) return -1 ;
//         pow[0] = 1;
//         for(int i = 1 ; i < n ; i++ )
//         {
//             pow[i] = pow[i-1] * base ;
//         }
//         hashh[0] = haystack[0] - 'a' + 1;
//         for(int i = 1 ; i < n ; i++)
//         {
//             hashh[i] = hashh[i-1] * base + haystack[i] - 'a' + 1;
//         }

        
//         ull comp = needle[0] - 'a' + 1;
//         for(int i = 1 ; i< n1 ; i++)
//         {
//             comp = comp * base + needle[i] -'a' + 1;

//         }
//         ull ans =  hashh[n1 -1 ];
//         if(ans == comp) return 0 ; 
//         for(int i = 1 ; i <= n - n1 ; i++)
//         {
//             ans = hashh[i + n1 - 1] - hashh[i -1] * pow[n1];
        
//             if(ans == comp) return i; 
//         }
//         return -1;


        
//     }
// string a, b ;
// int main()
// {
//     ios::sync_with_stdio(0) ,cin.tie(0) , cout.tie(0);
//     a = "abcabc";
//     b = "cab";
//     int m = strStr(a , b);
//     cout<< m << "\n";
//     return 0;
// }
#include<bits/stdc++.h>
using namespace std;
using ll = long long ;
using ull = unsigned long long ;
const int base = 499;
const int N = 1e4 + 5;
ull poW[N];
ull hashh[N];
void build(ull a[] ,int n)
{
    a[0] = 1;
    for(int i = 1 ; i < n ; i++)
    {
        a[i] = a[i -1 ] * base;
    }

}
void build2(ull a[] , string s  )
{
    int n = s.size();
    a[0] = s[0] - 'a' + 1;
    for(int i = 1; i < n ; i++)
    {
        a[i] = a[i -1 ] * base + s[i] - 'a' + 1;
    }
}
ull build3( string s)
{
    ull ans = s[0] - 'a' + 1;
    for(int i = 1 ; i < s.size() ; i++)
    {
        ans  = ans * base + s[i] -'a' + 1;
    }
    return ans ;
}

ull ope( ull a[] , int l , int r)
{
    if( l == 0 ) return a[r];
    return a[r] - a[l -1] * poW[r - l + 1];
}


string ori , ndl;
ull res  = 0;
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0 ) ,cout.tie(0);
    ori = "abcabc";
    ndl = "a";
    int n = ori.size();
    int m = ndl.size();
    if(n < m ) {
        cout<< "-1"<<"\n";
        return 0;
    };
    build(poW, n);
    build2(hashh ,ori );
    ull ans = build3(ndl);
    
    res = hashh[0] ;
    if(res == ans ) {
        cout<<"0"<<"\n";
        return 0;
    }
    for(int i = 1 ; i + m - 1 < n ; i++)
    {
        if(ans == ope(hashh , i , i + m - 1)){
            cout<<i<<"\n";
            return 0;
        } 
    }
    cout<<"-1"<<"\n";
    return 0;
}

//lzy做法
// #include 
// using namespace std;
// using ull = unsigned long long;
// const int N = 1e5 + 9;
// const int P = 131;

// ull a[N];
// ull p[N];

// // 对于一个字符串，可以用数字代表其前n个字符
// // 只要将每一个字符都转成ASCII码，再将结果换成P进制数，就可以得到这串数字对应的哈希值
// // 根据规律，P=131或者13331时字符串的哈希值几乎不可能重复，因此P可以取131
// // 同时为了防止值太大，一般选取最后模上一个值Q，而当Q取2^64时也不容易重复
// // 所以我们可以将得到的字符串哈希放在unsigned long long，超出部分爆掉相当于自动取模
// // 得到了字符串的前缀和哈希数组，想要得到中间某个字串[l,r]的哈希值，只需要用r的哈希值减去l-1的哈希值乘以P^(r-l+1)
// // 例如：有ABCDE的哈希值和ABC的哈希值，想得到DE的哈希值，只需要将ABC乘P^2，得到ABC00的哈希值，相减就是DE哈希值

// ull getsubhash(int l, int r)
// {
//     return a[r] - a[l - 1] * p[r - l + 1];
// }

// int main()
// {
//     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
//     int n, m;
//     cin >> n >> m;
//     string s;
//     cin >> s;
//     p[0] = 1;
//     for (int i = 1; i <= n; i++)
//     {
//         a[i] = a[i - 1] * P + 1ull * s[i - 1];
//         p[i] = p[i - 1] * P;
//     }
//     while (m--)
//     {
//         int l1, r1, l2, r2;
//         cin >> l1 >> r1 >> l2 >> r2;
//         if (getsubhash(l1, r1) == getsubhash(l2, r2))
//             cout << "Yes" << '\n';
//         else
//             cout << "No" << '\n';
//     }
// }