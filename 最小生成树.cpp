//并查集算法 （K算法）
#include<bits/stdc++.h>
using namespace std;
vector<int> father ;
const int N1 = 501 ;
const int N2 = 1e4 + 5;
int num = 0;
int res = 0;
int find(int a )
{
    if(a != father[a])
    {father[a] = find(father[a]);
}
    return father[a];
}
void Union(int a , int b )
{
    int fa = find(a) , fb = find(b);
    if(fa != fb){
        father[fa] = fb;
    num++;
    }
    
}
bool cmp(vector<int> &a , vector<int> &b)
{
    return a[2] < b[2];
}
vector<vector<int>> bian;
int main()
{
    ios::sync_with_stdio(0),cin.tie(0) ,cout.tie(0);
    int n1 , n2 ;
    cin>> n1 >> n2 ;
    father.resize(n1 + 1);
    bian.resize(n2 , vector<int>(3));
    for(int i = 0 ; i < n1 + 1 ; i++)
    {
        father[i] = i ;
    }
    for(int i= 0 ; i < n2 ; i++)
    {
        for(int j = 0 ; j < 3 ; j++)
            cin>> bian[i][j] ;
    }
    sort(bian.begin() , bian.end() ,cmp);
    for(int i = 0 ; i < n2 ; i++)
    {
        if(find(bian[i][0]) != find(bian[i][1]))
        {
            Union(bian[i][0] , bian[i][1]);
            res += bian[i][2];
        }
        
    }
    if(num != n1 - 1) cout<<"orz"<<"\n";
    else cout<< res <<"\n";
    return 0;
    
    
    
    
    
}



//prim算法
#include<bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
vector<vector<pii>> graph;
// struct cmp{    
//     bool operator()(pair<int,int> &a , pair<int, int> &b){
//         return a.second > b.second;
//     }
// };
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;


int main()
{
    ios::sync_with_stdio(0) ,cin.tie(0) ,cout.tie(0); 
    
    int n  , m ;
    cin >> n >> m;

    graph.resize(n + 1);
    for(int i = 0 ; i < m ; i++)
    {
        int st, ed , idx;
        cin >> st  >> ed >> idx ;
        graph[st].push_back({ed , idx});
        graph[ed].push_back({st , idx}); 
    } 
    for(const auto &a: graph[1])
    {
        que.push({a.second , a.first});    //默认以pair的第一个元素排序
    }
vector<bool> visited(n + 1,false);
    visited[1] = true;
    int res = 0 ;
    int edge = 0 ;
    while(!que.empty())
    {
        auto[idx , to] = move(que.top());
        que.pop();
        if(!visited[to]) {
            visited[to] = true;
            res += idx;
            edge++;
            for(const pii &a: graph[to])
            {
                if(!visited[a.first])
                que.push({a.second ,a.first});
            }
        }
        else continue;
        
        if(edge == n - 1) break;
    }
    if(edge!= n - 1) cout<<"orz"<<"\n";
    else cout<< res <<"\n";
    return 0;
    
}



