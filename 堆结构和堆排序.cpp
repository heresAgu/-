#include<bits/stdc++.h>
using namespace std;
vector<int> arr = { 1,4,25,634,36,6,3,256,6,2,525,463};





    void heapinsert( vector<int>& a , int i)   //和父亲比较
    {
        while(a[i] > a[(i-1)/2])
        {
            swap(a[i] , a[(i-1)/2] );
            i = (i-1)/2;
        }
    }

    void heapify(vector<int>& a , int i , int size)   // 和孩子比较
    {
        int l = 2 * i +1 ;
        while(l < size )
        {
            int best = l + 1 < size && a[l] < a[l+1 ] ? l+1 : l;
            best = a[best]> a[i]? best : i ;
            if(best == i) break;
            swap(a[best] , a[i]);
            i = best;
            l = i *2 + 1;   

        }
    }
    void  heapsort1(vector<int>& a )
    {
        int n = a.size();
        for(int i = 0 ; i < n ; i++ )
        {
            heapinsert(a , i);
        }
        int size = n ;
        while(size>1)
        {
            size--;
            swap(a[0] ,a[size]);
            heapify(a, 0 , size);

        }
    }
    void heapsort2(vector<int>& a) 
    {
		int n = a.size();
		for (int i = n - 1; i >= 0; i--) 
		heapify(a, i, n);
        int size = n;
		while (size > 1) {
			swap(a[0] , a[--size]);
			heapify(a, 0, size);
		}
	
    }

    vector<int> sortArray(vector<int>& a) {
        
        
        //heapsort1(a);
        heapsort2(a);

    return a;

        
    }


//遍历函数
void bl(vector<int> &a)
{
    vector<int>::iterator it ;
    for(it = a.begin() ; it != a.end() ; it++)
    {
        cout<<*it<<" ";

    } 
    cout<<"\n";
} 
int main()

{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    sortArray(arr);
    bl(arr);
    return 0;
}