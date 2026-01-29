//a*算法 即是dijkstra算法的优化 解决到达一个点的最小代价
// 在进入小根堆时加上了特定距离参数
//一般距离参数有 曼哈顿距离 ，对角线距离（横纵坐标差取最大值） ， 欧氏距离（勾股定理）
//注意到 当距离参数的值 <= 实际距离 此时效率最大且准确 大于时会出现错误



//floyd算法 给定邻接图/有向无向边  求出到达一点的最短路径  时间o(n^3) 所以一般用于点较少的题(n<=100)
//遍历bridge 使得是否存在a->b 使得a->bridge->b 的距离能否缩短   最终a->b的距离是最小的
//可以处理负权边  但是不能出现负环   dj算法完全不能处理负权边
//且注意到 floyd算法可以一次性处理所有任意两点距离(多源) 而dj只能处理单源
//https://www.luogu.com.cn/problem/P2910

#include<bits/stdc++.h>
using namespace std;
const int MAXN = 102;
const int MA = 10002;
int grip[MAXN][MAXN];
int path[MA];
void floyd(int N )
{
    for(int br = 1 ; br <= N ; br ++)    //注意到  floyd算法一定要先遍历bridge点
    {
        for(int i = 1 ; i <=  N ; i++)
        {
            for(int j = 1 ; j <=N ; j++)
            {
                if(grip[i][j] > grip[i][br] + grip[br][j])
                    grip[i][j] = grip[i][br] + grip[br][j];
            }
        }
    }
}
int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int N , M ;
    cin >> N >> M ;
    for(int i = 1 ; i <= M ; i++)    
    {
        cin >> path[i];
    }
    for(int i = 1 ; i <= N ; i++)    //本题岛屿下标从1开始 
    {
        for(int j = 1 ; j <= N ; j++)
        {
            cin >> grip[i][j];
        }
    }
    floyd(N);
    int ans = 0 ;
    for(int i = 2 ; i <= M ; i++)
    {
        ans += grip[path[i-1]][path[i]] ;
    }
    cout<< ans << "\n";
    return 0 ;
    
}



//一道bellman-ford算法优解题
https://leetcode.cn/problems/cheapest-flights-within-k-stops/submissions/686006203/ 
//在不超过k次转机的情况下 求出最低票价花费
class Solution {  // 显然单单bfs 爆空间
public:
    using pii = pair<int , int> ;
    vector<vector<pii>> graph;
    queue<pii> que ;
    vector<int> dist ;
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        int n1 = flights.size();
        graph.resize(n);
        dist.resize(n , 1e9);
        for(int i = 0 ; i < n1 ; i ++)
        {
            graph[flights[i][0]].push_back((pii){flights[i][1] , flights[i][2]});
        }
        int quelen = graph[src].size();
        for(const pii& t : graph[src] )
        {
            que.push(t);
        }
        int quelevel = 0 ;
        dist[src] = 0 ;
        while(!que.empty() && quelevel <= k)
        {
            int quelen2 = 0 ;
            for(int i = 0 ; i < quelen ; i ++)
            {
                auto[tar , dis] = que.front();
                que.pop();
                if(dist[tar] > dis) dist[tar] = dis ;
                for(const pii& t : graph[tar])
                {
                    auto [a , b] = t;
                    que.push({a , b + dist[tar]});
                    quelen2 ++ ;
                }
            }
            quelevel++;
            quelen = quelen2 ;
        }
        return dist[dst] == 1e9 ? -1 : dist[dst];
    }
};

class Solution {     //较优做法 让换航班次数作为一个参数入队列  节省一定空间
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // 构建邻接表
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& flight : flights) {
            graph[flight[0]].emplace_back(flight[1], flight[2]);
        }
        
        // 记录到达每个节点所需的最小价格，按中转次数分层
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        
        // 队列存储 (节点, 当前价格, 已用中转次数)
        queue<tuple<int, int, int>> q;  // (node, price, stops)
        q.emplace(src, 0, 0);
        
        while (!q.empty()) {
            auto [node, price, stops] = q.front();
            q.pop();
            
            // 如果已经超过 k 次中转，不再继续扩展
            if (stops > k) continue;
            
            for (const auto& [neighbor, cost] : graph[node]) {
                int newPrice = price + cost;
                // 如果找到更便宜路径，更新并继续扩展
                if (newPrice < dist[neighbor]) {
                    dist[neighbor] = newPrice;
                    q.emplace(neighbor, newPrice, stops + 1);
                }
            }
        }
        
        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};


class Solution {     //同样  可以用dijkstra算法  对价格排序 从而第一次得到的dist[dst]便是正解
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // 构建邻接表
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& flight : flights) {
            graph[flight[0]].emplace_back(flight[1], flight[2]);
        }
        
        // 优先队列，按价格排序
        priority_queue<tuple<int, int, int>, 
                      vector<tuple<int, int, int>>, 
                      greater<tuple<int, int, int>>> pq;
        // 存储 (价格, 节点, 已用中转次数)
        pq.emplace(0, src, 0);
        
        // 记录到达每个节点在不同中转次数下的最小价格
        vector<vector<int>> dp(n, vector<int>(k+2, INT_MAX));
        dp[src][0] = 0;
        
        while (!pq.empty()) {
            auto [price, node, stops] = pq.top();
            pq.pop();
            
            // 如果到达目的地，直接返回（优先队列确保第一个找到的是最小的）
            if (node == dst) return price;
            
            // 如果已经用了 k 次中转，不能再继续
            if (stops > k) continue;
            
            for (const auto& [neighbor, cost] : graph[node]) {
                int newPrice = price + cost;
                int newStops = stops + 1;
                
                // 只有在更便宜的情况下才更新
                if (newPrice < dp[neighbor][newStops]) {
                    dp[neighbor][newStops] = newPrice;
                    pq.emplace(newPrice, neighbor, newStops);
                }
            }
        }
        
        return -1;
    }
};


//最后方法 最优 利用bellman-ford    //由于要记录中转航班的次数 所以需要两个数组(dist , next )不断代换 通过代换次数来记录经过航班
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        int n2 = flights.size();
        vector<int> dist(n , INT_MAX);
        dist[src] = 0 ;
        for(int i = 0 ; i <= k ; i ++)
        {
            bool changed = false ;
            vector<int> next = dist ;
            for(int j = 0 ; j < n2 ; j++)
            {
                if(dist[flights[j][0]] != INT_MAX) 
                {
                    next[flights[j][1]] = min(dist[flights[j][0]]+ flights[j][2] ,next[flights[j][1]] );
                    changed = true;
                }
                
            }
            if(!changed) break;
            dist = next ;
        }
        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};

//我们知道bellman-ford算法本质是不断遍历所有点  使得当distance中的每一个数据都不变时（即松弛操作全部做完），此时的distance是最后答案
//spfa算法相当于是对bellman-ford算法的优化 
//spfa用一个entered数组（记录是否在队列里） 加上一个queue队列 如果数值有变化 将其走向的终点的点放入队列 同时entered改成true
//如果这个终点已经在队列了 那就不用放入 entered同样改true
//spfa节约的是常数时间 
//发现 bellman-ford+spfa算法结构和dijkstra有点像 但是 dj需要一个visited数组 而spfa原理是不断地修改最小值 不能有visited数组 
//同时 dj无法处理负值边 

https://www.luogu.com.cn/problem/P3385#ide
#include<bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
int t, n, m;
const int N = 2e3 + 5;
const int M = 3e3 + 5;
vector<vector<pii>> graph(N);
vector<int> dist(N, INT_MAX);
vector<int> cnt(N, 0);  // 记录入队次数
vector<bool> inQueue(N, false);

bool spfa(int s) {
    dist.assign(N, INT_MAX);
    cnt.assign(N, 0);
    inQueue.assign(N, false);
    
    queue<int> q;    //注意到 spfa不需要像dj一样 记录已经走的距离 它只是和dist[from] + edge 和 dist[to] 作比较
    dist[s] = 0;
    q.push(s);
    inQueue[s] = true;
    cnt[s] = 1;
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        inQueue[u] = false;
        
        for (auto& [v, w] : graph[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                if (!inQueue[v]) {
                    cnt[v]++;
                    if (cnt[v] >= n) {  // 入队次数达到n，存在负环
                        return true;
                    }
                    q.push(v);
                    inQueue[v] = true;
                }
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> t;
    while (t--) {
        cin >> n >> m;
        
        // 清空图
        for (int i = 1; i <= n; i++) {
            graph[i].clear();
        }
        
        // 读入边
        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            graph[u].push_back({v, w});
            if (w >= 0) {
                graph[v].push_back({u, w});
            }
        }
        
        // 检测负环
        bool hasNegativeCycle = false;
        
            if (spfa(1))  // 从1检测
                hasNegativeCycle = true;
                
        
        if (hasNegativeCycle) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
      