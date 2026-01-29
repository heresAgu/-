https://leetcode.cn/problems/course-schedule-ii/
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        queue<int> que;    //注意到如果要求字典序最小 把队列换成小根堆！   
        vector<int> indegree(numCourses);   //入度表
        vector<int> ans ;
        for(int i = 0 ; i < prerequisites.size() ; i++)
        {
            graph[prerequisites[i][1]].push_back(prerequisites[i][0]);
            indegree[prerequisites[i][0]]++;
        }

        for(int i = 0 ;  i< numCourses ; i++)
        {
            if(indegree[i] == 0 ) que.push(i);
        }
        while(!que.empty())
        {
            int cur = que.front();
            ans.push_back(cur);
            que.pop();
            for(int i = 0 ; i < graph[cur].size() ; i ++)
            {
                indegree[graph[cur][i]]--;
                if(indegree[graph[cur][i]] == 0) que.push(graph[cur][i]);
            }
        }
        if(ans.size() != numCourses ) return {};
        return ans ;
    } 
};




https://leetcode.cn/problems/stamping-the-sequence/    拓扑排序 戳印序列
class Solution {
public:
    vector<int> movesToStamp(string stamp, string target) {
    int n1 = stamp.size();
    int n2 = target.size();
    queue<int> que;
    vector<vector<int>> graph(n2);
    vector<int> indegree(n2 - n1 + 1 , 0);
    vector<int> ans;
    for(int i = 0 ; i< n2 - n1 + 1 ; i++ )
    {
        for(int j = 0 ; j < n1 ; j++)
        {
            if(target[i + j] != stamp[j])
            {
                indegree[i]++;
                graph[i+j].push_back(i);
            }
        }
    }
    int n = indegree.size();
    for(int i = 0 ; i < n ; i++)
    {
        if(indegree[i] == 0) que.push(i);
    }
    vector<bool> visited(n2); 
    while(!que.empty())
    {
        int cur = que.front();
        que.pop();
        ans.push_back(cur);

        for(int j = 0 ; j < n1 ; j++)
        {
            if(!visited[cur + j])
            {
                visited[cur + j] = true;
                for(int i = 0 ; i < graph[cur + j].size() ; i++  )
                {
                    indegree[graph[cur + j][i]]--;
                    if(indegree[graph[cur + j][i]] == 0)
                    {
                        que.push(graph[cur + j][i]);
                    }
                }

            }
                
        }
    }
    for(int i = 0 ; i< indegree.size() ; i++)
    {
        if(indegree[i] != 0) return {};
    }
    reverse(ans.begin() ,ans.end());
    return ans;
    }
};