https://leetcode.cn/problems/network-delay-time/
//第一种写法 用struct ，visited
//注意到这种方法和prim算法类似 但有一些区别：prim是最小生成树的并查集算法优化 ，求累计和 。
// 而dijkstra的基础写法 后项需要前项累加和 即distance[end] = distance[start ] + dist;
//也可以如第二种写法
//实际上 dijkstra算法和一般bfs的区别就在于这是优先队列
class Solution {
public:
struct dot{
    int st , ed , idx;
};
struct cmp{
    bool operator()(dot &a , dot&b){
        return a.idx > b.idx;
    }
};
    vector<vector<dot>> graph;
    vector<int> visited;
    priority_queue<dot , vector<dot> , cmp > que;
    vector<int> distance;
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        graph.resize(n + 1);
        visited.resize(n + 1 , false);
        distance.resize(n + 1, 1e9);
        int tlen = times.size();
        for(int i = 0 ;i < tlen ; i++)
        {
            graph[times[i][0]].push_back({times[i][0], times[i][1] , times[i][2]});
        }
        //初始化开始
        for(const dot &a : graph[k])
        {
            que.push({a.st , a.ed , a.idx});
        }
        visited[k] = true;
        distance[k] = 0 ;
        while(!que.empty()) 
        {
            auto[from , to , idx ]= que.top();
            que.pop();
            if(!visited[to] && idx + distance[from] < distance[to]  )
            {
                distance[to] = idx + distance[from];
                for(const dot& a : graph[to])
                {
                    if(!visited[a.ed] && a.idx + distance[a.st] < distance[a.ed])   //满足两个条件才能入小根堆 可以减少时间 
                    {
                        que.push(a);
                    }
                 }
            }

        }
        int maxtime = 0;
       for(int i = 1 ; i <= n ; i++)
       {
            if(distance[i] == 1e9)  return -1;
            maxtime = max( maxtime , distance[i]);
       }return maxtime;
        
        
    }
};


//第二种写法  用pair 
class Solution {
public:
    struct Edge {
        int to, weight;  // 只存储必要信息
    };
    
    vector<vector<Edge>> graph;
    vector<int> distance;
    
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // 初始化
        graph.resize(n + 1);
        distance.resize(n + 1, 1e9);
        distance[k] = 0;
        
        // 构建邻接表
        for(const auto& time : times) {
            int u = time[0], v = time[1], w = time[2];
            graph[u].push_back({v, w});
        }
        
        // 使用优先队列，存储(距离, 节点)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k});  // 从源点开始
        
        while(!pq.empty()) {
            auto [dist, node] = pq.top();
            pq.pop();
            
            // 如果当前距离大于已记录的最小距离，跳过
            if(dist > distance[node]) continue;
            
            // 更新邻接节点
            for(const Edge& edge : graph[node]) {
                int newDist = dist + edge.weight;
                if(newDist < distance[edge.to]) {
                    distance[edge.to] = newDist;
                    pq.push({newDist, edge.to});   //这里的newDist已经包含了之前累加和 
                }                                  // 所以队列不需要记录start节点
            }
        }
        
        // 计算最大距离
        int maxtime = 0;
        for(int i = 1; i <= n; i++) {
            if(distance[i] == 1e9) return -1;
            maxtime = max(maxtime, distance[i]);
        }
        return maxtime;
    }
};


https://leetcode.cn/problems/path-with-minimum-effort/   最小体力消耗路径
class Solution {
public:

struct Node{
    int a , b , dist;
};
struct cmp{
    bool operator()(const Node &a , const Node &b)
    {
        return a.dist > b.dist;
    }
};

// vector<vector<int>> distance;   //如果只是求[m-1][n-1] 位置的话 不需要distance数组 如果要求每一个位置 则需要
vector<vector<bool>> visited;

int move[5] = { -1 , 0 , 1 , 0 , -1 };
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();
        // distance.resize(m , vector<int>(n , INT_MAX));
        visited.resize( m , vector<bool>(n , false ));



        priority_queue<Node , vector<Node> , cmp> heap;
        // distance[0][0] = 0;

        heap.push((Node){0 , 0 , 0});

        while(!heap.empty())
        {
            auto[a , b , dist] = heap.top();
            heap.pop();
            if(visited[a][b]) continue;
            visited[a][b] = true;
            
            if(a == m -1 && b == n - 1){
                return dist;
            }
            for(int k = 0 ; k < 4 ; k++)
            {
                int na = a + move[k];
                int nb = b + move[k+1];
                if(na >=0 && na <m && nb >=  0 && nb < n &&!visited[na][nb] ){
                    int curdist = max(dist  , abs(heights[na][nb] - heights[a][b]) );
                    heap.push((Node){na , nb , curdist});
                    // distance[na][nb] = curdist;
                }
            }

        }
        return -1;

    }
};




https://leetcode.cn/problems/swim-in-rising-water/
class Solution {
public:
    struct node{
        int a , b , time;
    };
    struct cmp{
        bool operator()(const node& a , const node &b)
        {
            return a.time > b.time;
        }
    };
    // vector<vector<int>> distance;   只求[n-1][n-1]位置 不用distance   表格无需建图
    vector<vector<bool>> visited;
    int move[5] = { -1 , 0 , 1 , 0 , -1};   //move数组
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        // distance.resize(n , vector<int>( n , INT_MAX));
        visited.resize(n , vector<bool>(n , false));

        priority_queue<node, vector<node> , cmp> heap;    //小根堆
        heap.push({0 , 0 , grid[0][0] });
        while(!heap.empty())
        {
            auto[a , b , time] = heap.top();
            heap.pop();
            if(visited[a][b]) continue;
            visited[a][b] = true;
            // distance[a][b] = time ;
            if(a == n - 1 && b == n -1 ){
                return time ;
            }
            for(int i = 0 ; i < 4 ;i++)
            {   
                int na = a + move[i];
                int nb = b + move[i+1];
                if(na>= 0 && na <n && nb >=0 &&nb < n && !visited[na][nb])    //注意到如果[na][nb]已经是最优解 弹出了 那么就没必要入队列
                {
                    heap.push({na , nb , grid[na][nb] > time ? grid[na][nb]  : time});
                }
            }
        }
        // return distance[n-1][n-1] ;
        return -1;

    }
};