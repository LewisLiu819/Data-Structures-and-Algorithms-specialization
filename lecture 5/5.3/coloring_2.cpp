#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> edges(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges[u].push_back(v);
        edges[v].push_back(u);
    }

    cout << n * 3 + m * 3 << ' ' << n * 3 << '\n';
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < 3; j++) {
            cout << 3 * (i - 1) + j + 1 << ' ';
        }
        cout << '0' << '\n';
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = j + 1; k < 3; k++) {
                cout << -(3 * (i - 1) + j + 1) << ' ' << -(3 * (i - 1) + k + 1) << ' ' << '0' << '\n';
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j : edges[i]) {
            if (i < j) {
                for (int k = 0; k < 3; k++) {
                    cout << -(3 * (i - 1) + k + 1) << ' ' << -(3 * (j - 1) + k + 1) << ' ' << '0' << '\n';
                }
            }
        }
    }

    return 0;
}