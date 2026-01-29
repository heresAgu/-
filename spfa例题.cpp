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
    
    queue<int> q;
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
      