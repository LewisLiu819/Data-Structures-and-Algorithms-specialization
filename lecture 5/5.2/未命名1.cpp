#include <vector>
#include <iostream>

using namespace std;

class Simplex {
public:
    vector<vector<double>> a;
    int m, n;

    Simplex(const vector<vector<double>>& a) : a(a), m(a.size()), n(a[0].size() - 1) {}

    void pivot(int r, int s) {
        double inv = 1.0 / a[r][s];
        for(int i=0; i<=m; ++i) {
            if(i != r) {
                for(int j=0; j<=n; ++j) {
                    if(j != s) {
                        a[i][j] -= a[r][j] * a[i][s] * inv;
                    }
                }
            }
        }
        for(int j=0; j<=n; ++j) {
            if(j != s) a[r][j] *= inv;
        }
        for(int i=0; i<=m; ++i) {
            if(i != r) a[i][s] *= -inv;
        }
        a[r][s] = inv;
    }

    int solve(vector<double>& x) {
        while(true) {
            int r = -1, s = -1;
            for(int j=0; j<n; ++j) {
                if(s < 0 || a[m][j] < a[m][s]) s = j;
            }
            if(a[m][s] >= -1e-9) break;
            for(int i=0; i<m; ++i) {
                if(a[i][s] > 1e-9) {
                    if(r < 0 || a[i][n]/a[i][s] < a[r][n]/a[r][s]) r = i;
                }
            }
            if(r < 0) return -1; // 无界
            pivot(r, s);
        }
        while(true) {
            int r = -1, s = -1;
            for(int i=0; i<m; ++i) {
                if(r < 0 || a[i][n] < a[r][n]) r = i;
            }
            if(a[r][n] >= -1e-9) break;
            for(int j=0; j<n; ++j) {
                if(a[r][j] < a[r][s]) s = j;
            }
            if(s < 0) return 1; // 无解
            pivot(r, s);
        }
        x = vector<double>(n);
        for(int i=0; i<m; ++i) {
            if(a[i][n] < n) x[a[i][n]] = a[i][n];
        }
        return 0; // 有解
    }
};

int main() {
    vector<vector<double>> a = {
        { -1, -2, 0, 0, 0, 0 },
        { 1, 1, 1, 0, 0, 3 },
        { 2, 1, 0, 1, 0, 8 },
        { 1, 2, 0, 0, 1, 6 },
    };
    Simplex simplex(a);
    vector<double> x;
    int res = simplex.solve(x);
    if(res == -1) {
        cout << "Ifinity" << endl;
    } else if(res == 1) {
        cout << "No solution" << endl;
    } else {
        cout << "Bounded solution"<< endl;
        for(double xi : x) {
            cout << xi << " ";
        }
        cout << endl;
    }
    return 0;
}
