#include<bits/stdc++.h>
using namespace std;
set<int> se;   //自动从小到大排列 自动去重
map<int ,int> mp;
   
void print(set<int> &a)
{
    set<int> :: iterator it = a.begin();
    for(it = a.begin() ; it != a.end() ; it++) 
    {
        cout<< *it << " ";
    }
}  
void print2(map<int ,int> &a)
{
    map<int,int > :: iterator it = a.begin();
    for(it = a.begin() ; it != a.end() ; it++) 
    {
        cout<< it->first << " " << it->second << "\n"; 
    } 
}  
int main() 
{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    int n , num ; 
     cin>> n ;
    mp[1] = 5;
    mp.insert(pair<int , int > ( 2 ,2));
    print2(mp);
    for(int i = 0 ; i < n ; i ++)
    {
        cin>>num ;
        // se.insert( num );     //插入
        mp[num] ++;

    }
    cout<<mp.count(1)<<"\n";  //统计key出现次数   注意map ，set中可以用count代替find
    auto it = mp.find(1) ; //按key查找
    if(it!= mp.end())
    {
        cout<<it-> first<<" " <<it->second<<"\n";
    }
    else cout<<"no"<<"\n";

    // print(se);
    print2(mp);


    mp.erase(2) ;  // 按key删除
    

    // auto m = se.find(1); // 查找1 返回auto指针 logn复杂度
    // cout<< *m << "\n";
    map<int , int > mp2;
    mp2.swap(mp);
    print2(mp2);
    //交换两个map


    return 0;
    
    
}