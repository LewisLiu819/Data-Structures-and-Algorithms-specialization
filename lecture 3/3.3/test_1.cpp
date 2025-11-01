#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int MAXN = 100005;
vector<int> G[MAXN]; 
int color[MAXN]; 

bool bfs(int s) { 
    queue<int> q;
    q.push(s);
    color[s] = 1; 
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = 0; i < G[u].size(); i++) {
            int v = G[u][i];
            if (color[v] == color[u]) return false; 
            if (color[v] == 0) { 
                color[v] = -color[u];
                q.push(v);
            }
        }
    }
    return true;
}

bool isBipartite(int n) { 
    for (int i = 1; i <= n; i++) {
        if (color[i] == 0) { 
            if (!bfs(i)) return false; 
        }
    }
    return true;
}

int main() {
    int n, m;
    cin >> n >> m; 
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u); 
    }
    if (isBipartite(n)) {
        cout << "1" << endl;
    } else {
        cout << "0" << endl;
    }
    return 0;
}
