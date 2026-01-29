https://leetcode.cn/problems/as-far-from-land-as-possible/
class Solution {
public:
    vector<vector<int>> que;
    vector<vector<bool>> exist;
    int move[5] = {-1 , 0 , 1 ,0 , -1};
    int r , l ;
    int seas = 0 ;
    int maxDistance(vector<vector<int>>& grid) {
        //初始化数组大小
        int n = grid.size();
        exist.resize(n+ 1 , vector<bool>(n + 1));
        que.resize(n * n + 1 , vector<int>(2));
        r = 0 , l = 0 ;
        //初始化exist数组 ，que初始化
        for(int i = 0 ; i< n ; i++)
        {
            for(int  j = 0 ; j < n ; j ++)
            {
                if(grid[i][j] == 1 )
                {
                    exist[i][j] = true;
                    que[r][0] = i;
                    que[r][1] = j;
                    r++;
                }
                else {
                    exist[i][j] = false ;
                    seas++;
                }
            }
        }
        //特判
        if(seas == 0 || seas == n * n) return -1 ;
        int level = 0 ;
        //bfs 遍历
        while(l < r)
        {
            level ++ ;
            int size = r - l ;
            for(int k = 0 , x , y , nx , ny ; k < size ; k++)//入队列
            {
                x = que[l][0];
                y = que[l++][1];
                for(int i = 0 ; i < 4 ; i++)//四个方向
                {
                    nx = x + move[i];
                    ny = y + move[i + 1];
                    if(nx >= 0 && ny >= 0 && nx < n && ny < n && !exist[nx][ny])
                    {
                        que[r][0] = nx;
                        que[r++][1] = ny;
                        exist[nx][ny] = true;
                    }
                }
            }
        }
    return level - 1 ;
    }



    //第二种写法
    using pii = pair<int ,int>;
    queue<pii> que;
    int move[5] = { -1 , 0 , 1 , 0 , -1};
    int maxDistance(vector<vector<int>>& grid) {
        int n = grid.size();
        int size = 0;
        int land = 0;
        for(int i = 0 ; i < n ; i++)
        {
            for(int j = 0 ; j < n ; j ++)
            {
                if(grid[i][j] == 1) {
                grid[i][j] = 2;
                que.push(pii{i, j});   
                land++;
                size ++;
                }
            }
        }
        if(land == 0 || land == n * n ) return -1 ;
        int seas = 0;
        while(!que.empty())    //快一些
        {
            int levelsize = que.size();
            for(int i = 0 ; i < levelsize  ; i++)
            {
                // int x = que.front().first;
                // int y = que.front().second;
                auto [x ,y ] = move(que.front());   //快一些    //可以用move函数 直接赋值节省空间
                que.pop();
                
                for(int j = 0 ; j < 4; j ++)
                {
                    int nx = x + move[j];
                    int ny = y + move[j + 1];
                    if( nx>= 0 && ny >= 0 && nx < n && ny < n && grid[nx][ny] == 0)
                    {
                        grid[nx][ny] =2 ;
                        que.push(pii{nx,ny});
                        
                    }
                }
                
            }
            seas++;
        }


    
    return seas - 1;

    }
};