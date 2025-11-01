#include <iostream>
#include <iomanip>
#include <vector>
#include <exception>
#include <cmath>
 
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::exception;
 
 
bool check_if_better(const vector<vector<double>>& restriction_matrix,const vector<double>& variable_values, const vector<double>& pleasure_num, double& prev_value)
{
    //this function checks both if it's better and is valid;
    //It also updates the prev_value into "pres_value";
    
    for(int i=0;i<restriction_matrix.size();i++)
    {
        double result = 0;
        for(int j=0;j<restriction_matrix[i].size()-1;j++)
        {
            result += restriction_matrix[i].at(j) * variable_values[j];
        }
        
        if(result > restriction_matrix[i].at(restriction_matrix[i].size() - 1)) // check whether it satisfies the restrictions
        {
            return false;
        }
    }
    
    double pres_value = 0;
    for(int i=0;i<pleasure_num.size();i++)
    {
        pres_value += pleasure_num[i] * variable_values[i];
    }
    
    const double epsilon = 1e-5;
    if (abs(pres_value - prev_value) / (abs(pres_value) + abs(prev_value)) < epsilon)
    {
        return false;
    }
    else if (pres_value > prev_value)
    {
        prev_value = pres_value;
        return true;
    }
    else
    {
        return false;
    }

}
 
void swap_equations(vector< vector<double>>& matrix, int equation_1, int equation_2)
{
    if(equation_1 == equation_2)
    {
        return;
    }
    std::swap(matrix[equation_1], matrix[equation_2]);
}
 
void scale(vector< vector<double>>& matrix, int equation_index, double scale_num)
{
    if(scale_num == 0 || scale_num == 1)
    {
        return;
    }
    if(scale_num < 0)
    {
        scale_num = scale_num * -1;
    }
    for(int i=0;i<matrix[equation_index].size();i++)
    {
        matrix[equation_index].at(i) /= scale_num;
    }
}
 
void subtract(vector< vector<double>>& matrix, int equation_1, int equation_2, double muti)
{
    if(muti == 0)
    {
        return;
    }
    for(int i=0;i<matrix[equation_1].size();i++)
    {
        matrix[equation_1].at(i) -= matrix[equation_2].at(i) * muti;
    }
}
 
void Gaussian_Elimination(vector<vector<double>>& matrix)
{
    int n = matrix.size();
    int m = matrix[0].size();

    for (int i = 0; i < n; i++)
    {
        // Find pivot for column i:
        int pivot_row = i;
        for (int j = i+1; j < n; j++)
        {
            if (abs(matrix[j][i]) > abs(matrix[pivot_row][i]))
                pivot_row = j;
        }
        swap(matrix[i], matrix[pivot_row]);

        if (abs(matrix[i][i]) < 1e-10)
        {
            cout << "No solution" << endl;
            exit(0);
        }

        // Eliminate column i:
        for (int j = i+1; j < n; j++)
        {
            double ratio = matrix[j][i] / matrix[i][i];
            for (int k = i; k < m; k++)
                matrix[j][k] -= matrix[i][k] * ratio;
        }
    }

    // Check for no solution or infinite solutions
    for (int i = 0; i < n; i++)
    {
        int num_of_zero = 0;
        for (int j = 0; j < m-1; j++) // -1 to exclude the result column
        {
            if (abs(matrix[i][j]) < 1e-10)
                num_of_zero++;
        }
        if (num_of_zero == m-1 && abs(matrix[i][m-1]) > 1e-10)
        {
            cout << "No solution" << endl;
            exit(0);
        }
        if (num_of_zero == m-1)
        {
            cout << "Infinity" << endl;
            exit(0);
        }
    }
}
 
int main()
{
    int restriction_num,variable_num;
    cin>>restriction_num>>variable_num;
    vector< vector<double>> restriction_matrix(restriction_num, vector<double>(variable_num + 3)); // +3 for the slack variable, surplus variable and the result

    //store the restrictions;
    for(int i=0;i<restriction_num;i++)
    {
		char inequality = '<';
        for(int j=0;j<variable_num;j++)
        {
            cin>>restriction_matrix[i].at(j);
            if(restriction_matrix[i].at(j) < 0)
            {
            	inequality = '>';
			}
        }
        
        //cin>>inequality;
        if(inequality == '<')
        {
            restriction_matrix[i].at(variable_num) = 1; // coefficient for the slack variable
            restriction_matrix[i].at(variable_num + 1) = 0; // coefficient for the surplus variable
        }
        else if(inequality == '>')
        {
            restriction_matrix[i].at(variable_num) = 0; // coefficient for the slack variable
            restriction_matrix[i].at(variable_num + 1) = -1; // coefficient for the surplus variable
        }
    }

    //store result;
    for(int i=0;i<restriction_num;i++)
    {
        cin>>restriction_matrix[i].at(variable_num + 2);
    }

    //store pleasure num;
    vector<double> pleasure_num(variable_num + 2);
    for(int i=0;i<variable_num;i++)
    {
        cin>>pleasure_num[i];
    }
    pleasure_num[variable_num] = 0; // the pleasure value for the slack variable is 0
    pleasure_num[variable_num + 1] = 0; 
    //this step checks whether there is a solution
    Gaussian_Elimination(restriction_matrix);
    
    vector<double> variable_value(variable_num);
    double pres_result = 0;
 
	double step = 1.0;
    while (step > 1e-9)
    {
        bool updated = false;
        for (int pres_variable = 0; pres_variable < variable_num; pres_variable++)
        {
            while (true)
            {
                variable_value[pres_variable] += step;
                if (!check_if_better(restriction_matrix, variable_value, pleasure_num, pres_result))
                {
                    variable_value[pres_variable] -= step;
                    break;
                }
                updated = true;
            }
        }
        if (!updated)
            step /= 2.0;
    }
	
    cout<<std::fixed<<std::showpoint<<std::setprecision(15);
    cout<<"Bounded solution"<<endl;
    for(int i=0;i<variable_value.size();i++)
    {
        cout<<variable_value[i]<<' ';
    }
    cout<<endl;
    
    return 0;
}
 
