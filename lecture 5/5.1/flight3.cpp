#include <vector>
#include <iostream>
using std::vector;
using std::cin;
using std::cout;
using std::endl;

vector<vector<int>> g;
vector<int> mt;
vector<bool> used;
int n, m;

bool try_kuhn(int v) 
{
    if (used[v]) return false;
    used[v] = true;
    for (int to : g[v]) {
        if (mt[to] == -1 || try_kuhn(mt[to])) {
            mt[to] = v;
            return true;
        }
    }
    return false;
}

int main() 
{
    cin >> n >> m;
    g.resize(n);
    mt.assign(m, -1);
    used.resize(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int x; cin >> x;
            if (x) g[i].push_back(j);
        }
    }


    for (int v = 0; v < n; ++v) {
        fill(used.begin(), used.end(), false);
        try_kuhn(v);
    }

    vector<int> ans(n, -1);
    for (int i = 0; i < m; ++i) {
        if (mt[i] != -1) ans[mt[i]] = i + 1;
    }

    for (int i : ans) {
        cout << i << " ";
    }
    return 0;
}
