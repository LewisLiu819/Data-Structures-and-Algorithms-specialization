#include <iostream>
#include<stdio.h>
#include<stdlib.h>  
#include<string.h>
#include<math.h>
#include<iostream>
using namespace std;

#define M 1000			//��M��
#define zero 0.000001		//��Ϊ0�Ĵ���
#define maxn 100				//���������С

float matrix[maxn][maxn], x[maxn]; //xΪ�������	  //matrix��������ϵ�����󣨴��Լ�������е�ϵ����Ŀ�꺯����ϵ����
int a[maxn]; //�ж���Щ�ǻ�����   0:�ǻ���,1:����
int m; 		//���̱�����
int n;		//Լ��������
int type;	//�������Сֵ������,0:��С 1:���
int Loose_variable; 	//�ɳڱ�����
int Remain_variable;	//ʣ�������
int Artificial_variable;	//�˹�������
int total_variable;		//�ܱ�����
int base[maxn];			//������������±�
int T = 0;		//���ڴ���м�������������
int Duo = 0;			//�Ƿ���ڶ��ı�־
int non = 0;	//��nonΪ1��ʱ�������ǰ�޿��н�

void Other_update(int in, int temp) {
	float c = 0;
	for (int i = 0; i <= n; i++) {
		c = matrix[i][in] / matrix[temp][in];

		if (i != temp) {       //����Ԫ����  �������н��д���
			for (int j = 0; j <= total_variable; j++) {
				matrix[i][j] = matrix[i][j] - matrix[temp][j] * c;		//aij-asj/ask��aik��aij   ��  bi-bs/ask��aik��bi
			}
		}
	}
}

void Main_update(int in, int temp) {	//temp��Ӧ��Ԫ���У�in��Ӧ��Ԫ����
	for (int i = 0; i <= total_variable; i++) {
		if (i != in) {
			matrix[temp][i] = matrix[temp][i] / matrix[temp][in]; //  bs/ask �� bs
		}
	}
	matrix[temp][in] = 1;			//  1��ask
}

int ExchangeOut(int* temp, int in) {		//�󻻳���
	int i;
	float minn = 10000;
	for (i = 0; i < n; i++) {      //������aik>0�������صĦȣ���=bi/aik.��ʵ���Ͼ���matrix[i][total_variable] / matrix[i][in]��    ��k������in��
		if (fabs(matrix[i][in]) >= zero && (matrix[i][total_variable] / matrix[i][in] >= 0) && minn > matrix[i][total_variable] / matrix[i][in]) {
			minn = matrix[i][total_variable] / matrix[i][in];
			*temp = i;
		}
	}

	for (i = 0; i < total_variable; i++) {
		if (a[i] == 1 && matrix[*temp][i] == 1)
			return i;			//���ػ����������±꣨ǰ�����������֮ǰΪ��������
	}
}

int Is_unbounded(int in) {   //�����޽����ж�
	float maxx = -1;
	for (int i = 0; i < n; i++) {
		if (fabs(matrix[i][in]) >= zero && maxx < matrix[i][total_variable] / matrix[i][in]) {
			maxx = matrix[i][total_variable] / matrix[i][in];
		}
	}
	if (maxx < 0)  return 1;
	return 0;
}

void FinalResult() {	//������ս��
	//if (type == 0) printf("\nĿ�꺯����СֵΪ: %f", -matrix[n][total_variable]);
	//else printf("\nĿ�꺯�����ֵΪ: %f��  ", matrix[n][total_variable]);
	//cout << "��Ӧ�Ļ����н�Ϊ��(";
	//for (int i = 0; i < total_variable - 1; i++) {
	//	printf("%.2f,", x[i]);
	//}
	//printf("%.2f)\n", x[total_variable - 1]);
	//cout << "ԭ����Ľ�����Ϊ��(";
	for (int i = 0; i < m; i++) {
		printf("%.15f ", x[i]);
	}
}

int Duojie() {			//�ǻ��������������ж�
	for (int i = 0; i < total_variable; i++) {			//�ڷǻ�������Ӧ�ļ��������ж�
		int flag = 0;
		for (int j = 0; j < T; j++) {
			if (i + 1 == base[j]) {			//������Ӧ�Ż�����
				flag = 1;
				break;
			}
		}

		if (!flag) {			//�Էǻ������ļ��������д���
			if (fabs(matrix[n][i]) <= zero) {		//��Ϊ����Ϊ0�����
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
		if (fabs(x[i]) >= zero) {     //�����������д��ڷ�����˹�����
			printf("Infinity");			//�޿��н�
			non = 1;
			return;
		}
	}
}

int Min_test() {        //�����С���������±�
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

int test_number() {		//���м�������0�Ƚ�
	for (int i = 0; i < total_variable; i++) {
		if (fabs(matrix[n][i]) >= zero) {
			if (matrix[n][i] < 0)
				return 0;
		}
	}
	return 1;
}

void Print_factor() {		//����м�ϵ���ͼ�����
	memset(base, 0, sizeof(base));			//�������������
	T = 0;
	int temp = 0;
	//cout << "����������������������������������������������������������������������������������������������������������\n";
	for (int i = 0; i < n; i++) {
		for (int k = temp; k < total_variable; k++) {
			if (a[k] == 1) {
				//printf("X%d ", k + 1);		//�������������
				base[T++] = k + 1;				//���������±�洢��base��
				temp = k + 1;
				k = total_variable;
			}
		}
	}
}

void Base_solution() {	//�����������ֵ���ǻ�������Ϊ0
	for (int i = 0; i < n; i++)
		for (int j = 0; j < total_variable; j++)
			if (matrix[i][j] == 1 && a[j] == 1) {   //���統ǰĳ�������ǻ�����������һ���������
				x[j] = matrix[i][total_variable];		//��Ϊ�ǻ�����ȫ����0�����������ֵ���ڷ�����ֵ
				j = total_variable;
			}
	for (int i = 0; i < total_variable; i++)
		if (a[i] == 0) x[i] = 0;			//�ǻ�������0
}


void Initial_test() {  //�����ʼ������
	if (Artificial_variable != 0) {
		for (int i = m + Loose_variable + Remain_variable; i < total_variable; i++) {
			for (int j = 0; j < n; j++) {
				if (matrix[j][i] == 1) {       //�ж���ЩԼ�������м������˹�����
					for (int k = 0; k <= total_variable; k++) {	//�˲���Ϊ��M�����еļ�����Rj�ļ��㣬������matrix������
						matrix[n][k] = matrix[n][k] - matrix[j][k] * M;		//�˴���M��Ϊ�˹�������Ӧ��ϵ��
					}
					j = n;		//������ǰѭ��
				}
			}
		}
	}
}

void Initial_base() {	//��ʼ���û���������Ӧ�±����a������  ��ʣ����˹�������ʼ��Ϊ������
	int i;
	for (i = 0; i < m + Loose_variable; i++)
		a[i] = 0;
	for (i = m + Loose_variable; i < total_variable; i++)		//��ʼ�ٶ�ĳЩ����Ϊ��������������������Ҫ��Լ����������ͬ��
		a[i] = 1;					//��m + Loose_variable��s-1��Ӧ��x����Ϊ������
}

void Merge(float loose[][maxn], float remain[][maxn], float artificial[][maxn], float b[]) {
	int i, j;			//��ϵ���������Ƚ��ж��ɳڣ��������������кϲ�������������ϲ�ʣ��������˹�����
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
		matrix[i][total_variable] = b[i];			//������ÿһ�����Ϊ������ֵ
	}

	//����ΪĿ�꺯��zϵ��������
	for (i = m; i < m + Loose_variable + Remain_variable; i++)//���ɳڱ�����ʣ�����ϵ����0
		matrix[n][i] = 0;
	for (i = m + Loose_variable + Remain_variable; i < total_variable; i++)
		matrix[n][i] = M;		//���õ��Ǵ�M������martix�����Ӧ���˹�����������һ���ϴ��ϵ��
	matrix[n][total_variable] = 0;
}

void SetZero(float c[][maxn], int row, int vol) {
	for (int i = 0; i < n; i++) {
		if (i != row)
			c[i][vol] = 0;	//ȷ�������������ڵ�ǰ�У�row����vol��Ϊ1�������У�������Լ���У�����Ϊ0
	}
}

void Input(float b[], int expression[]) {     //��������ĳ���
	cin >> n >> m;
	for (int i = 0; i < n; i++) 
		for (int j = 0; j < m; j++)
			cin >> matrix[i][j];
	for (int i = 0; i < n; i++) {
		cin >> b[i];
		expression[i] = 0;
	}
	for (int i = 0; i < m; i++)
		cin >> matrix[n][i];			//matrix�ڵ�n�д���Ŀ�꺯���е�ϵ��
	type = 1;
	for (int i = 0; i < m; i++)		//��Ŀ�꺯��Z�е�ϵ����
		matrix[n][i] = -matrix[n][i];
}

void Normal(float b[], int expression[]) {
	float loose[maxn][maxn];	//�ɳڱ�������
	float remain[maxn][maxn];	//ʣ���������
	float artificial[maxn][maxn]; //�˹���������
	Loose_variable = Remain_variable = Artificial_variable = 0;
	for (int i = 0; i < n; i++) {     //����Լ����������ʽ���ж�
		if (expression[i] == 0) {      //�����������ΪС�ڵ���
			remain[i][Remain_variable++] = 1;		//����һ��ʣ�����
			SetZero(remain, i, Remain_variable - 1); //ȷ�����е������ж�Ӧ��ϵ��Ϊ0
		}

		if (expression[i] == 1) {      //����
			artificial[i][Artificial_variable++] = 1;		//����һ���˹�����
			SetZero(artificial, i, Artificial_variable - 1);  //ȷ�����е������ж�Ӧ��ϵ��Ϊ0
		}

		if (expression[i] == 2) {      //���ڵ���
			artificial[i][Artificial_variable++] = 1;	//��ȥһ���ɳڱ������ټ���һ���˹�����
			loose[i][Loose_variable++] = -1;
			SetZero(artificial, i, Artificial_variable - 1);
			SetZero(loose, i, Loose_variable - 1);
		}
	}

	total_variable = Loose_variable + Remain_variable + Artificial_variable + m;  //���ӵ����ֱ�������ԭĿ�꺯����������m�������ܱ�����
	Merge(loose, remain, artificial, b);		//�����ӵı�����Ӧ��ϵ���ͺϲ���ԭ����ϵ����
	Initial_base(); //��ʼ���û���������Ӧ�±����a������
	Initial_test(); //�����ʼ������
	//Print_head(); //��ӡ��ͷ
}

void Simplex() {            //�����η��㷨
	int in;	//��������
	int out; //��������
	int temp = 0;

	while (1) {     //ѭ��Ѱ�����Ž�
		Base_solution(); //����������н�
		Print_factor(); //�����м����Ĵ�ӡ��ϵ�����󣩺ͼ�����
		//iteration_Result(); //���������  �ǻ�����Ϊ0   ÿ�ε����Ľ��Ŀ�꺯��ֵ
		if (!test_number()) in = Min_test(); //����С�������±꣬��Ӧ�Ż�������±�
		else {
			//cout << "����������������������������������������������������������������������������������������������������������\n";
			if (Artificial_variable != 0) Is_solution();    //�ж��Ƿ��п��н�
			Duojie();   //��Ҫ���ж�����Ž���ж�

			if (!non) {		//���������޿��н���������������Ž⡣
				if (Duo == 0){		//��������Ψһ������
					cout << "Bounded solution" << endl;
					FinalResult();
				}
			}
			//cout << "\n**************************************************************************************************************" << endl;
			return;
		}

		if (Is_unbounded(in)) {         //�ж��޽����
			//cout << "����������������������������������������������������������������������������������������������������������\n";
			printf("Infinity");
			//cout << "\n**************************************************************************************************************" << endl;
			return;
		}
		out = ExchangeOut(&temp, in); //���������
		Main_update(in, temp);  //��Ԫ���С���Ԫ���и���
		Other_update(in, temp); //����������Ԫ�ؽ��и��±任
		swap(a[in], a[out]);   //���ڽ����Ļ����������˽�������˴��������±������a�е�ֵҲ�ᷢ������
	}
}

int main() {
	int expression[maxn];//����������ţ�����С�ڵ��ڣ�
	float b[maxn]; //������ֵ

	Input(b, expression);      //�������������
	Normal(b, expression);     //��Ϊ��׼��
	//Gaussian_Elimination(expression)
	Simplex();                 //�����η�������

	return 0;
}
