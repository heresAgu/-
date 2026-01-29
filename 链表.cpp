#include<bits/stdc++.h>   //一般不会使用forward_list 不方便  直接使用双链表  list
using namespace std;
void bl(list<int> a)
{
    list<int>:: iterator it = a.begin();
    for(it = a.begin() ; it!= a.end() ;it++)
    {
        cout<< *it<<  " ";
    } 
    cout<<"\n";
} 
int main()
{
    list<int> mylist =  {1,2,3,4,5};
    bl(mylist);
    list<int> emptylist;
    mylist.push_back(6);
    mylist.push_front(0);
    //在指定位置插入
    auto it = mylist.begin();
    advance(it , 2);
    mylist.insert(it , 4);

    bl(mylist);

    //删除元素
    //1 删除所有的4
    mylist.remove(4);    //注意到删除特定元素使用 remove 函数 而不是erase
    bl(mylist);

    //2 删除头尾
    mylist.pop_front();
    mylist.pop_back();
    bl(mylist);

    //3 删除指定位置
    it = mylist.begin();
    advance(it , 3);
    mylist.erase(it);
    bl(mylist);

    list<int> mylist2 = { 5 ,5, 2, 8, 1, 9};
    mylist2.sort();
    bl(mylist2);
    mylist2.reverse();
    bl(mylist2);

    //去重
    mylist2.sort();
    mylist2.unique();
    bl(mylist2);

    //合并两个有序链表
    list<int> listA = {1, 3, 5};
    list<int> listB = {2, 4, 6};
    listA.merge(listB);    
    bl(listA);
    bl(listB);//此时listB 变成空链表

    return 0;
}