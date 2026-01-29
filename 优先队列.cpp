//优先队列  栈顶永远是排序最高项（最优元素） 
#include<iostream>
#include<queue>
using namespace std;
struct node{
        int x ,y;
        // bool operator < (const node &b)const{     //重载运算符做法
        //     return this->x < b.x;
        // }
    };  
struct comparenode{
    bool operator()(const node &a , const node &b){    //小于的话大的先出
        if(a.x != b.x)
        return a.x<b.x;
        else return a.y < b.y;
    }
};
int main(){
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    priority_queue<int, vector<int> ,greater<int>> num;    // greater 从小到大  less从大到小 默认less
    num.push(1);
    num.push(5);
    num.push(5);
    num.push(12);
    num.push(-4);

    cout<< "  num:"<<num.size() <<'\n';
    while(!num.empty())
    {
        cout<<num.top()<<'\n';
        num.pop();
    }
    cout<<'\n';


    //2
    priority_queue<node ,  vector<node> , comparenode>  pos;    //注意格式
    pos.push((node){1,5});
    pos.push((node){2,5});
    pos.push((node){4,6});
    pos.push((node){-3,4});
    pos.push((node){-1,5});
    pos.push((node){4,7});
    cout<<pos.size() <<'\n';
    // node a;
    while(!pos.empty())
    {
        cout<< pos.top().x << "," << pos.top().y<<'\n';
        pos.pop();
        // a = pos.top();
        // cout<<a.x<<endl;
    } 
    return 0;
}