#include<bits/stdc++.h>
using namespace std;
const int MAXN = 10 ;
int arr[MAXN];


void quicksort(int l , int r )
{
    if(l >= r )
    return ;

    int ranidx = l+ rand() % (r - l + 1);
    int pivot = arr[ranidx];

    int a = l ;
    int xi = 0;

    for(int i = l ; i <= r ; i ++)
    {
        if(arr[i] <= pivot) 
        {
            swap(arr[i] , arr[a]);
            if(arr[a] == pivot)
            {
                xi = a ;
            }
            a++;
        }

    }
    swap(arr[a-1] , arr[xi]);    //   这里的a 是大于值pivot的第一个元素的下标 因此交换时要和a-1的元素交换

    quicksort(l , a-2);    //同样的 在这里要是a-2
    quicksort(a , r);

}




int main()
{
    ios::sync_with_stdio(0),cin.tie(0) , cout.tie(0);
    srand(time(0));
    int n ;
    cin >> n ;
    for(int i = 0 ; i< n ; i++)
    {
        cin >> arr[i];
    }

    quicksort(0 , n-1);

    for(int i = 0 ; i < n ; i ++)
    {
        cout<< arr[i] << "\n" ;
    }
    return 0 ;
}


/*
5
4 4 2 1 5 

6 
1 4 2 3 1 6
*/
