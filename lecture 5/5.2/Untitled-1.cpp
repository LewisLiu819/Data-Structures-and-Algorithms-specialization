#include <iostream>
#include<stdio.h>
#include<stdlib.h>  
#include<string.h>
#include<math.h>
#include<iostream>
using namespace std;

#define M 1000
#define zero 0.000001
#define maxn 100

float matrix[maxn][maxn], x[maxn];
int a[maxn];
int m;
int n;
int type;
int Loose_variable;
int Remain_variable;
int Artificial_variable;
int total_variable;
int base[maxn];
int T = 0;
int Duo = 0;
int non = 0;

void Other_update(int in, int temp) {
	float c = 0;
	for (int i = 0; i <= n; i++) {
		c = matrix[i][in] / matrix[temp][in];

		if (i != temp) {
			for (int j = 0; j <= total_variable; j++) {
				matrix[i][j] = matrix[i][j] - matrix[temp][j] * c;
			}
		}
	}
}

void Main_update(int in, int temp) {
	for (int i = 0; i <= total_variable; i++) {
		if (i != in) {
			matrix[temp][i] = matrix[temp][i] / matrix[temp][in];
		}
	}
	matrix[temp][in] = 1;
}

int ExchangeOut(int* temp, int in) {
	int i;
	float minn = 10000;
	for (i = 0; i < n; i++) {
		if (fabs(matrix[i][in]) >= zero && (matrix[i][total_variable] / matrix[i][in] >= 0) && minn > matrix[i][total_variable] / matrix[i][in]) {
			minn = matrix[i][total_variable] / matrix[i][in];
			*temp = i;
		}
	}

	for (i = 0; i < total_variable; i++) {
		if (a[i] == 1 && matrix[*temp][i] == 1)
			return i;
	}
}

int Is_unbounded(int in) {
	float maxx = -1;
	for (int i = 0; i < n; i++) {
		if (fabs(matrix[i][in]) >= zero && maxx < matrix[i][total_variable] / matrix[i][in]) {
			maxx = matrix[i][total_variable] / matrix[i][in];
		}
	}
	if (maxx < 0)  return 1;
	return 0;
}

void FinalResult() {
	for (int i = 0; i < m; i++) {
		printf("%.15f ", x[i]);
	}
}

int Duojie() {
	for (int i = 0; i < total_variable; i++) {
		int flag = 0;
		for (int j = 0; j < T; j++) {
			if (i + 1 == base[j]) {
				flag = 1;
				break;
			}
		}

		if (!flag) {
			if (fabs(matrix[n][i]) <= zero) {
				printf("No solution");
				Duo = 1;
				return 0;
			}
		}
	}
	return 0;
}

void Is_solution() {
	for (int i = m + Loose_variable + Remain_variable; i < total_variable; i++) {
		if (fabs(x[i]) >= zero) {
			printf("Infinity");
			non = 1;
			return;
		}
	}
}

int Min_test() {
	int temp = 0;
	float min = matrix[n][0];
	for (int i = 1; i < total_variable; i++) {
		if (min > matrix[n][i]) {
			min = matrix[n][i];
			temp = i;
		}
	}
	return temp;
}

int test_number() {
	for (int i = 0; i < total_variable; i++) {
		if (fabs(matrix[n][i]) >= zero) {
			if (matrix[n][i] < 0)
				return 0;
		}
	}
	return 1;
}

void Print_factor() {
	memset(base, 0, sizeof(base));
	T = 0;
	int temp = 0;
	for (int i = 0; i < n; i++) {
		for (int k = temp; k < total_variable; k++) {
			if (a[k] == 1) {
				base[T++] = k + 1;
				temp = k + 1;
				k = total_variable;
			}
		}
	}
}

void Base_solution() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < total_variable; j++)
			if (matrix[i][j] == 1 && a[j] == 1) {
				x[j] = matrix[i][total_variable];
				j = total_variable;
			}
	for (int i = 0; i < total_variable; i++)
		if (a[i] == 0) x[i] = 0;
}


void Initial_test() {
	if (Artificial_variable != 0) {
		for (int i = m + Loose_variable + Remain_variable; i < total_variable; i++) {
			for (int j = 0; j < n; j++) {
				if (matrix[j][i] == 1) {
					for (int k = 0; k <= total_variable; k++) {
						matrix[n][k] = matrix[n][k] - matrix[j][k] * M;
					}
					j = n;
				}
			}
		}
	}
}

void Initial_base() {
	int i;
	for (i = 0; i < m + Loose_variable; i++)
		a[i] = 0;
	for (i = m + Loose_variable; i < total_variable; i++)
		a[i] = 1;
}

void Merge(float loose[][maxn], float remain[][maxn], float artificial[][maxn], float b[]) {
	int i, j;
	for (i = 0; i < n; i++) {
		for (j = m; j < m + Loose_variable; j++) {
			if (loose[i][j - m] != -1) matrix[i][j] = 0;
			else matrix[i][j] = -1;
		}

		for (j = m + Loose_variable; j < m + Loose_variable + Remain_variable; j++) {
			if (remain[i][j - m - Loose_variable] != 1) matrix[i][j] = 0;
			else matrix[i][j] = 1;
		}

		for (j = m + Loose_variable + Remain_variable; j < total_variable; j++) {
			if (artificial[i][j - m - Loose_variable - Remain_variable] != 1) matrix[i][j] = 0;
			else matrix[i][j] = 1;
		}
		matrix[i][total_variable] = b[i];
	}

	for (i = m; i < m + Loose_variable + Remain_variable; i++)
		matrix[n][i] = 0;
	for (i = m + Loose_variable + Remain_variable; i < total_variable; i++)
		matrix[n][i] = M;
	matrix[n][total_variable] = 0;
}

void SetZero(float c[][maxn], int row, int vol) {
	for (int i = 0; i < n; i++) {
		if (i != row)
			c[i][vol] = 0;
	}
}

void Input(float b[], int expression[]) {
	cin >> n >> m;
	for (int i = 0; i < n; i++) 
		for (int j = 0; j < m; j++)
			cin >> matrix[i][j];
	for (int i = 0; i < n; i++) {
		cin >> b[i];
		expression[i] = 0;
	}
	for (int i = 0; i < m; i++)
		cin >> matrix[n][i];
	type = 1;
	for (int i = 0; i < m; i++)
		matrix[n][i] = -matrix[n][i];
}

void Normal(float b[], int expression[]) {
	float loose[maxn][maxn];
	float remain[maxn][maxn];
	float artificial[maxn][maxn];
	Loose_variable = Remain_variable = Artificial_variable = 0;
	for (int i = 0; i < n; i++) {
		if (expression[i] == 0) {
			remain[i][Remain_variable++] = 1;
			SetZero(remain, i, Remain_variable - 1);
		}

		if (expression[i] == 1) {
			artificial[i][Artificial_variable++] = 1;
			SetZero(artificial, i, Artificial_variable - 1);
		}

		if (expression[i] == 2) {
			artificial[i][Artificial_variable++] = 1;
			loose[i][Loose_variable++] = -1;
			SetZero(artificial, i, Artificial_variable - 1);
			SetZero(loose, i, Loose_variable - 1);
		}
	}

	total_variable = Loose_variable + Remain_variable + Artificial_variable + m;
	Merge(loose, remain, artificial, b);
	Initial_base();
	Initial_test();
}

void Simplex() {
	int in;
	int out;
	int temp = 0;

	while (1) {
		Base_solution();
		Print_factor();
		if (!test_number()) in = Min_test();
		else {
			if (Artificial_variable != 0) Is_solution();
			Duojie();

			if (!non) {
				if (Duo == 0){
					cout << "Bounded solution" << endl;
					FinalResult();
				}
			}
			return;
		}

		if (Is_unbounded(in)) {
			printf("Infinity");
			return;
		}
		out = ExchangeOut(&temp, in);
		Main_update(in, temp);
		Other_update(in, temp);
		swap(a[in], a[out]);
	}
}

int main() {
	int expression[maxn];
	float b[maxn];

	Input(b, expression);
	Normal(b, expression);
	Simplex();

	return 0;
}
