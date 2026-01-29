#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 6;
using ll = long long ;
int a[N];
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    for(int i = 9 ; i>= 0; i--)
    {
        a[i] = 10 - i;
    }

    //1 直接排序
    // for(int i = 0 ; i<10 ; i++)
    // {
    //     int min = a[i];
    //     int t = i;
    //     for(int j = i ; j< 10 ; j++)
    //     {
    //         if(a[j] < min)
    //         {
    //             t = j;
    //             min = a[j];
    //         }
    //     }
    //     if(t != i) {
    //         int temp = a[i];
    //         a[i] = a[t];
    //         a[t] = temp;
    //     }
    // }
    
    //2 冒泡排序
    // for(int i = 0 ; i < 9 ; i++)
    // {
    //     for(int j = 8 ; j >=i  ; j--)

    //     {
    //         if(a[j] > a[j + 1]){
    //             swap(a[j] , a[j + 1]);
    //         }
    //     }
    // }


    //3插入排序
    // for(int i = 1 ; i < 10 ; i++)
    // {
    //     for(int j  = 0 ; j< i ; j ++)
    //     {
    //         if(a[i] < a[j] )
    //         {
    //             int temp = a[i] ;
    //             for(int p = i  - 1 ; p >= j; p--) 
    //             {
    //                 a[p + 1] = a[p];
    //             }
    //             a[j] = temp; 
    //         }
    //     }
    // }

    //sort函数
    sort(a,a + 10 );

    //输出
    for(int i = 0 ; i < 10 ; i++)
    {
        cout<<a[i]<<" "<<'\n';
    }
    return 0;
}