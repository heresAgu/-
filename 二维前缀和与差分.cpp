// //1139. 最大的以 1 为边界的正方形
// class Solution {
// public:
// int get(vector<vector<int>>& grid, int i , int j )
//         {
//             if(i<0 || j < 0) return 0;
//             return grid[i][j];
            
//         }
//     void build(int m ,int n , vector<vector<int>>& grid)
//     {
//         for(int i = 0 ; i < m ; i ++)
//         {
//             for(int j = 0 ; j < n ; j++)
//             {
//                 grid[i][j] += get(grid , i - 1 , j) + get(grid , i , j - 1) - get(grid, i - 1 , j -1) ;

//             }
//         }
//     }
//     int sum(int a , int b , int c ,int d , vector<vector<int>>& grid) // (a,b) to (c , d)
//     {
//         return  (get(grid , c , d) -get(grid , c , b- 1) -get(grid , a-1 , d) + get(grid , a-1 ,b -1));

//     }

//     int largest1BorderedSquare(vector<vector<int>>& grid) {
//         int m = grid.size();
//         int n = grid[0].size();
//         build(m , n , grid);
//         if(sum(0 , 0 , m-1 ,n-1 ,grid )== 0)
//         return 0;

//         int ans = 1;
//         for(int i = 0 ; i < m ; i++)
//         {
//             for(int p = 0 ; p < n ; p ++)
//             {
//                 for(int c = i + ans , d = p + ans  , k = ans +1 ; c <m && d < n ; c++ , d++ , k ++)
//                 {
//                     if(sum(i,p,c,d,grid) - sum(i+1 ,p+1 , c-1 , d-1 , grid) == (k -1)<< 2 )
//                     {
//                         ans = k;
//                     }
//                 }
//             }
//         }
//         return ans * ans;

//     }
    
// };
//铺地毯 差分方法
#include<bits/stdc++.h>
using namespace std;
const int N = 1005;
int arr1[N][N];
void pt( int a , int  b , int c  , int d , int arr[][N] )
{
    arr[a][b]  ++;
    arr[c+1][d+1]++;
    arr[a][d+1]--;
    arr[c+1][b]--;
}
int get(int a , int b , int arr[][N])
{
    if(a<0 || b < 0 ) return 0;
    return arr[a][b];
}
void build( int arr[][N] ,int n)
{
    int m1 = n;
    int n1 = n;
    
    for(int i = 1 ; i <=m1 ; i++ )
    {
        for(int j = 1 ; j <= n1 ; j++)
        {
            arr[i][j] += get(i-1 , j , arr) + get( i , j-1 , arr) - get( i-1 , j -1 , arr);
            
        }
    }
}
void outpu(int arr[][N] ,int n)
{
    int m1 = n;
    int n1 = n;
    
    for(int i = 1 ; i <=m1 ; i++ )
    {
        for(int j = 1 ; j <= n1 - 1 ; j++)
        {
            cout<<arr[i][j]<< " ";
        }
        cout<<arr[i][n1] <<"\n";
    }
}
int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    
    int n , m ;
    cin>>n >> m;
    while(m--)
    {
        int x1 ,y1 ,x2 ,y2;
        cin>>x1 >> y1 >> x2 >> y2;
        pt(x1,y1,x2,y2 , arr1);
        
        
        
    }
    build(arr1 , n);
    outpu(arr1 , n);
    
    
    return 0;
    
}

/*
5 3
2 2 3 3
3 3 5 5
1 2 1 4
*/