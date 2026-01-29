// #include<bits/stdc++.h>
// using namespace std;
// const int base = 131;
// const int N = 1e4 + 4;
// typedef unsigned long long ull;
// // int v(char a)
// // {
// //     if(a>='0' && a <= '9') return a - '0' + 1;
// //     else if(a>='A' && a <= 'Z' ) return a - 'A' +11 ;
// //     else if(a>= 'a' && a <= 'z') return a - 'a' + 37 ;
// //     return 0 ;
// // }

// // ull val(string& a)
// // {
// //     if(a.empty()) return 0;
// //     ull ans = v(a[0]);
    
// //     for(int i = 1 ; i <a.size()  ; i++)
// //     {
// //         ans = ans * base + v(a[i]);
// //     }
// //     return ans;
// // }
// // ull hashh[N];
// vector<ull> hashh;
// int n ;
// //set<ull> st;
// int main()
// {
//     ios::sync_with_stdio(0) , cin.tie(0) ,cout.tie(0);
//     cin>> n ;
    
//     while(n--)
//     {
//         string s ;
//         cin>>s ;
//         ull res = 0;
//         for(int i = 0 ; i < s.size() ; i ++)
//         {
//             res = res * base + s[i];   // 直接用ascii码作为每个符号的数字   2^64 直接取模
//         }
//         hashh.push_back(res);

//     } 
//     sort(hashh.begin() ,hashh.end());
    
//     // int n;
//     // int i = 0 ;
    
//     // cin >> n;
//     // int m = n ;
//     // while(m--)
//     // {
//     //     string t;
//     //     cin>> t;
        
//     //     // st.insert(h);
//     //     hashh[i] =val(t);
//     //     i++;
        
//     // }
//     // sort(hashh , hashh + n );
//     int res = 1;
//     for(int p = 1 ; p < hashh.size() ;p++ )
//     {
//         if(hashh[p] != hashh[p-1] ) res ++;
//     }
//     cout<< res ;
//     // cout << st.size() << "\n";
//     return 0;
// }


/*
5
abc
aaaa
abc
abcc
12345
*/
//模板题

#include<bits/stdc++.h>
using namespace std;
const int base = 131;
const int N = 1e4 + 4;
typedef unsigned long long ull;
vector<ull> hashh;
int n ;
int v(char a)   // a= 0 的时候 hash值不能等于0
{
    if(a>='0' && a <= '9') return a - '0' + 1;
    else if(a>='A' && a <= 'Z' ) return a - 'A' +11 ;
    else if(a>= 'a' && a <= 'z') return a - 'a' + 37 ;
    return 0 ;
}
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) ,cout.tie(0);
    cin>> n ;
    
    while(n--)
    {
        string s ;
        cin>>s ;
        ull res = 0;
        for(int i = 0 ; i < s.size() ; i ++)
        {
            res = res * base + v(s[i]);   // 直接用ascii码作为每个符号的数字   2^64 直接取模
        }
        hashh.push_back(res);

    } 
    sort(hashh.begin() ,hashh.end());
        int res = 1;
    for(int p = 1 ; p < hashh.size() ;p++ )
    {
        if(hashh[p] != hashh[p-1] ) res ++;
    }
    cout<< res ;
    
    return 0;
}