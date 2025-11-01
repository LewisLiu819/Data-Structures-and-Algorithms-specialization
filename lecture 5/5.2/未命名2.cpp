#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const double EPS = 1E-9;
const int INF = 2; // it doesn't actually have to be infinity or a large number

typedef vector<int> vi;
typedef vector<double> vd;
typedef vector<vd> vvd;

pair<vd, double> simplex(vvd& A, vd& b, vd& c) {
    int n = c.size(), m = b.size();
    vi B(m), N(n);
    vvd D(m+2, vd(n+2));
    vd x(n);

    for (int i=0; i<m; i++) for (int j=0; j<n; j++) D[i][j] = A[i][j];
    for (int i=0; i<m; i++) { B[i] = n+i; D[i][n] = -1; D[i][n+1] = b[i]; }
    for (int j=0; j<n; j++) { N[j] = j; D[m][j] = -c[j]; }
    D[m+1][n] = 1;

    while (true) {
        int r = m, s = n;
        for (int i=0; i<m; i++) if (D[i][n+1]<D[r][n+1]) r = i;
        for (int j=0; j<n; j++) if (D[m][j]>D[m][s]) s = j;
        if (D[m+1][n+1] < -EPS) r = m+1;
        if (r==m && s==n) break;

        if (D[r][s] >= EPS) {
            for (int j=0; j<=n; j++) if (D[r][j] < D[r][s]) s = j;
            if (D[r][s] >= -EPS) return make_pair(vd(), INF); // Unbounded
        } else {
            for (int i=0; i<m+2; i++) if (D[i][s] < D[r][s]) r = i;
            if (D[r][s] >= -EPS) return make_pair(vd(), -INF); // No feasible solution
        }

        double inv_piv = 1.0 / D[r][s];
        for (int i=0; i<m+2; i++) if (i != r)
            for (int j=0; j<n+2; j++) if (j != s)
                D[i][j] -= D[r][j] * D[i][s] * inv_piv;
        for (int j=0; j<n+2; j++) if (j != s) D[r][j] *= inv_piv;
        for (int i=0; i<m+2; i++) if (i != r) D[i][s] *= -inv_piv;
        D[r][s] = inv_piv;

        swap(B[r], N[s]);
    }

    for (int i=0; i<m; i++) if (B[i] < n) x[B[i]] = D[i][n+1];
    return make_pair(x, D[m][n+1]);
}

int main() {
    int n, m;
    cout << "Enter the number of variables: ";
    cin >> n;
    cout << "Enter the number of constraints: ";
    cin >> m;
    
    vvd A(m, vd(n));
    vd c(n), b(m);
    
    cout << "Enter the coefficients of the objective function:" << endl;
    for (int j = 0; j < n; ++j) {
        cin >> c[j];
    }

    cout << "Enter the matrix of constraints:" << endl;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> A[i][j];
        }
    }

    cout << "Enter the RHS of constraints:" << endl;
    for (int i = 0; i < m; ++i) {
        cin >> b[i];
    }

    pair<vd,double> result = simplex(A, b, c);

    cout << "Optimal value: " << result.second << "\n";
    cout << "Optimal solution:";
    for(int i=0; i<result.first.size(); i++)
        cout << " " << result.first[i];
    cout << "\n";

    return 0;
}

