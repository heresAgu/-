https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/
class Solution {
public:
using pii = pair<int , int>;
vector<vector<int>> distance ;    //储存原点到x，y的距离
deque<pii> que;   //双端队列
int MAXN = 1e9;    //最大值
int move[5] = {-1,0,1,0,-1};
    int minimumObstacles(vector<vector<int>>& grid) {
        int n1 = grid.size();
        int n2 = grid[0].size();
        distance.resize(n1 , vector<int>(n2,MAXN));
        distance[0][0] = 0 ;
        que.push_front({0,0});   //初始化 把（0，0） 放入队列
        while(!que.empty())
        {
            auto[a,b] = que.front();
            que.pop_front();                //从头部离开队列
            if(a == n1 - 1 && b == n2 - 1) return distance[a][b];  
            for(int i = 0 ; i< 4 ; i++)  //四个方向 bfs
            {
                int na = a + move[i];
                int nb = b + move[i + 1];
                if(na >= 0 && nb >= 0 && na < n1 && nb < n2 && distance[a][b] + grid[na][nb] < distance[na][nb])   //能够更新distance
                {
                    if(grid[na][nb] == 0) que.push_front({na , nb});   //如果代价是0 ， 从对头插入
                    else que.push_back({na,nb});   //如果代价是1 从对尾插入
                    distance[na][nb] = distance[a][b] + grid[na][nb];   
                }
            }
            
        }
        return -1 ;
    }
};


https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/
class Solution {
public:
using pii = pair<int , int>;
vector<vector<int>> dist;   
int MAXN = 1e9;
int movex[4] = {0 , 0 , 1 , -1 };
int movey[4] = {1 , -1 , 0 , 0 };
// int move[5][2] = {{} , {0 , 1} , {0 , -1} ,{1 , 0} , { -1 , 0}};   //比二维数组快一些
deque<pii> que;   //用数组替代deque 最优解
    int minCost(vector<vector<int>>& grid) {
        int n1 = grid.size();
        int n2 = grid[0].size();
        dist.resize(n1 , vector<int>(n2 , MAXN));
        dist[0][0] = 0;
        que.push_front({0 , 0});
        while(!que.empty())
        {
            auto[a,b] = que.front();
            if(a == n1 - 1 && b == n2 - 1) return dist[a][b] ;
            que.pop_front();
            for(int i = 0 ; i < 4 ; i++)
            {
                int na = a + movex[i];
                int nb = b + movey[i];
                int weight = grid[a][b] == i  + 1? 0 : 1;
                if(na >=0 && na < n1 && nb >= 0 && nb < n2 && dist[a][b] + weight < dist[na][nb])
                {
                    dist[na][nb] =  dist[a][b] + weight;
                    if(weight== 0 ) que.push_front({na,nb});
                    else que.push_back({na,nb});
                }
            }
        }
        return -1;
    }
};


https://leetcode.cn/problems/trapping-rain-water-ii/    接雨水2
class Solution {
public:
typedef struct{
    int x , y , level ;
}node;
struct mycmp{
    bool operator()(const node &a , const node&b)
    {
        return a.level > b.level;
    }
};
int move[5] = { -1 , 0 , 1 ,0 ,-1};
    priority_queue<node , vector<node> , mycmp> que;
    vector<vector<bool>> visited;
    int trapRainWater(vector<vector<int>>& height) {
        int n1 = height.size();
        int n2 = height[0].size();
        visited.resize(n1 , vector<bool>(n2 , false ));
        // for(int i = 0 ; i < n1 ; i ++)
        // {
        //     for(int j = 0 ; j < n2 ; j++)
        //     {
        //         if(i == 0 || i == n1- 1 || j == 0 || j == n2 -1 )
        //         {
        //             que.push((node){i,j,height[i][j]});
        //             visited[i][j] = true;
        //         }
        //     }
        // }
        for(int i = 0 ; i < n1 ; i++)
        {
            que.emplace((node){i,0,height[i][0]});
            que.emplace((node){i,n2-1,height[i][n2-1]});
            visited[i][0] = true;
            visited[i][n2-1] = true;
        }
        for(int i = 0 ; i < n2 ; i++)
        {
            que.emplace((node){0,i,height[0][i]});
            que.emplace((node){n1-1,i,height[n1-1][i]});
            visited[n1-1][i] = true;
            visited[0][i] = true;
        }
        int res = 0 ;
        while(!que.empty())
        {
            node blo = que.top();
            int a = blo.x;
            int b = blo.y;
            int h = blo.level;
            que.pop();
            res += h - height[a][b];
            for(int i = 0 ; i < 4 ; i++)
            {
                int na = a + move[i];
                int nb = b + move[i+1];
                if(na >= 0 && nb >= 0 && na <n1 && nb < n2 && !visited[na][nb])
                {
                    que.emplace((node){na , nb , max(height[na][nb] , h)});
                    visited[na][nb] = true;
                }
            }

        }
        return res ;

    }

};