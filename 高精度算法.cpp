#include<bits/stdc++.h>
using namespace std;
using ll = long long ;
const int N = 210;
string a , b;
int str1[N] , str2[N];  //可以不用
int res[N]  ;   //加法
int res2[N] ;      //减法
int res3[N] ;    //乘法
int str3[N] , str4[N];
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    getline(cin,a);
    getline(cin ,b);
    for(int i = 0 ; i < a.size() ; i++)
    {
        str1[i] = a[a.size() - i - 1] - '0';
    }
    for(int i = 0 ; i < b.size() ; i++)
    {
        str2[i] = b[b.size() - i - 1] - '0';
    }
    reverse(a.begin() , a.end());
    reverse(b.begin() , b.end());

    int len = a.size();
    if(a.size() < b.size())
    len = b.size();
    

    
    for(int i = 0 ; i < len ; i++)
    {
        res[i] = a[i] -'0' + b[i] -'0';
        //res[i] = str1[i] + str2[i];    //也可以直接使用reverse
        // cout<<res[i]<<endl;

    }
    //加法
    // for(int i = 0 ; i < len ; i++)
    // {
    //     if(res[i] >= 10){
    //         // cout<<res[i + 1] <<endl;
    //         res[i + 1] = res[i + 1] + res[i] /10;
    //         // cout<<res[i + 1] <<endl;
    //         res[i] =res[i] %10;
    //     }
    // }
    // if(res[len] == 0)
    // {
    //     for(int i = len - 1 ; i>= 0 ;i--)
    //     cout<<res[i];
    //     cout<<'\n';
    // }
    // else
    // {
    //     for(int i = len ; i>= 0 ;i--)
    //     cout<<res[i];
    //     cout<<'\n';
    // }
    


    //减法
    // //判断符号
    // char fu = '+';
    // if(a.size() < b.size()|| (a.size() == b.size() && a < b))
    // {
    //     fu = '-';
    //     swap(a,b);
    // }
    // for(int i = 0 ; i < len ; i++)
    // {
    //     res2[i] = a[i] - b[i];
    // }
    // //运算
    // for(int i = 0 ; i < len ; i++)
    // {
    //     if(res2[i] <0)
    //     {
    //         res2[i] = res2[i] + 10;
    //         res2[i + 1] -= 1;
    //     }
    // }
    // //判断最高位
    // int subidx  =  0;
    // for(int i = len - 1 ; i >= 0 ; i--)
    // {
    //     if(res2[i] != 0) 
    //     {
    //         subidx = i;
    //         break;
    //     }

    // }
    // //输出
    // if(fu=='-') cout<<fu;
    // for(int i  = subidx ; i >= 0 ; i--)
    // {
        
    //     cout<<res2[i];
    // }


    //高精度乘法 非负
  
    for(int i = 0 ; i < a.size() ;i++)
    {
        str3[i] = a[i] -'0';
    }
    for(int i = 0 ; i < b.size() ;i++)
    {
        str4[i] = b[i] -'0';
    }
    for(int i = 0 ; i < b.size() ; i++)
    {
        for(int j = 0 ; j < a.size() ; j++)
        {
            res3[j + i] = res3[j + i] + str3[j] * str4[i];
            if(res3[j + i] >= 10) 
            {
                res3[j + i + 1] += res3[j+ i] /10;
                res3[j + i ] = res3[j+ i] %10;
            }
        }
    } 
    for(int i = a.size() + b.size() + 1; i>= 0 ; i--)
    {
        if(res3[i] != 0 ) 
        {
            for(int p = i ; p >= 0 ; p--)
            {
                cout<<res3[p];
            }
            break;
        }
    }
    return 0; 
}


/*
111111111111
789698695795
*/
