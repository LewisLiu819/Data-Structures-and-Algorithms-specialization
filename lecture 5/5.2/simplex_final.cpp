#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

#define zero 1e-5 
#define M 1e+6

int find_in_variable(const vector<vector<double>>& simplex_matrix, const vector<int>& base_variables)
{
    int min_index = -1;
    double min_value = 1e+9;
    int target_func_index = simplex_matrix.size() - 1;

    for (int i = 0; i < simplex_matrix[target_func_index].size() - 1; i++)
    {
        if(simplex_matrix[target_func_index].at(i) < min_value)
        {
            bool is_base_variable = false;
            for (int j = 0; j < base_variables.size(); j++)
            {
                if(base_variables[j] == i)
                {
                    is_base_variable = true;
                    break;
                }
            }
        
            if (!is_base_variable && simplex_matrix[target_func_index][i] < 0)
            {
                min_index = i;
                min_value = simplex_matrix[target_func_index][i];
            }
        }
    }

    return min_index;
}

int find_out_variable(const vector<vector<double>>& simplex_matrix, int pivot_column)
{
    int min_index = -1;
    double min_value = 1e9;
    
    int RHS_index = simplex_matrix[0].size() - 1;
    int negative_num = 0;
    for (int i = 0; i < simplex_matrix.size() - 1; i++)
    {
        if(simplex_matrix[i][pivot_column] == 0)
        {
            continue;
        }
        double ratio = simplex_matrix[i].at(RHS_index) / simplex_matrix[i].at(pivot_column);
        if(ratio < 0)
        {
            continue;
        }
        if (ratio < min_value)
        {
            min_value = ratio;
            min_index = i;
        }
    }

    return min_index;
}

bool optimal_test(vector<vector<double>>& simplex_matrix)
{
    int objective_func_index = simplex_matrix.size() - 1;
    int positive_counter = 0;
    for (int i = 0; i < simplex_matrix[objective_func_index].size() - 1; i++)
    {
        if(simplex_matrix[objective_func_index].at(i) >= 0)
        {
            positive_counter++;
        }
    }
    
    if (positive_counter == simplex_matrix[objective_func_index].size() - 1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool unbounded_test(vector<vector<double>>& simplex_matrix, int pivot_column)
{
    int negative_counter = 0;
    for (int i = 0; i < simplex_matrix.size()-1; i++)
    {
        if (simplex_matrix[i].at(pivot_column) <= 0)
        {
            negative_counter++;
        }
        
    }
    
    if(negative_counter == simplex_matrix.size() - 1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void scale(vector<vector<double>>& matrix, int row_index, double scale_num)
{
    for (int i = 0; i < matrix[row_index].size(); i++)
    {
        matrix[row_index].at(i) /= scale_num;
    }
}

void substract(vector<vector<double>>& matrix, int row_index_1, int pivot_row, double muti)
{
    for (int i = 0; i < matrix[row_index_1].size(); i++)
    {
        matrix[row_index_1].at(i) -= matrix[pivot_row].at(i) * muti;
    }
    
}

void gaussian(vector<vector<double>>& simplex_matrix, int pivot_column, int pivot_row)
{
    scale(simplex_matrix, pivot_row, simplex_matrix[pivot_row][pivot_column]);
    
    for (int pres_row = 0; pres_row < simplex_matrix.size(); pres_row++)
    {
        if(pres_row != pivot_row) 
        {
            double muti = simplex_matrix[pres_row][pivot_column] / simplex_matrix[pivot_row][pivot_column];
            substract(simplex_matrix, pres_row, pivot_row, muti);
        }
    }
}

int simplex(vector<vector<double>>& simplex_matrix, vector<int>& current_base, vector<double>& variable_values)
{
    while (true)
    {
        int in_variable;
        int out_variable;

        if(optimal_test(simplex_matrix))
        {
            return 1;
        }
        in_variable = find_in_variable(simplex_matrix, current_base);

        if(unbounded_test(simplex_matrix, in_variable))
        {
            return 2;
        }
        out_variable = find_out_variable(simplex_matrix, in_variable);

        current_base[out_variable] = in_variable;

        gaussian(simplex_matrix, in_variable, out_variable);
    }
}

int main()
{
    int variable_num, constraint_num;

    cin>>constraint_num>>variable_num;
    int augmented_variable_num = variable_num + constraint_num;
    vector<vector<double>>  simplex_matrix(constraint_num + 1, vector<double>(variable_num + constraint_num*2 + 1));

    for(int i=0;i<constraint_num;i++)
    {
        for(int j=0;j<variable_num;j++)
        {
            cin>>simplex_matrix[i][j];
        }
    }

    int last_column = simplex_matrix[0].size() - 1;
    for(int i=0;i<constraint_num;i++)
    {
        cin>>simplex_matrix[i][last_column]; // the last column
    }

    for(int i=0;i<variable_num;i++)
    {
        int temp_var;
        cin>>temp_var; 
        simplex_matrix[simplex_matrix.size() - 1][i] = -temp_var;
    }

    for(int i=0;i<constraint_num;i++)
    {
        simplex_matrix[i][variable_num + i] = 1;
    }
    
    int objective_function_index = simplex_matrix.size() - 1;
    vector<bool> have_artificial(simplex_matrix.size(), false);

    for (int i = 0; i < simplex_matrix.size() - 1; i++)
    {
        int RHS_index = simplex_matrix[0].size()-1;
        if (simplex_matrix[i].at(RHS_index) < 0)
        {
            for (size_t j = 0; j < simplex_matrix[i].size(); j++)
            {
                simplex_matrix[i].at(j) *= -1;
            }
            
            augmented_variable_num++;
            simplex_matrix[i].at(augmented_variable_num - 1) = 1;
            have_artificial[i] = true;
            simplex_matrix[objective_function_index].at(augmented_variable_num - 1) = M;
            substract(simplex_matrix, objective_function_index, i, M);
        }
    }

    vector<int> current_base(constraint_num);
    int artificial_num = 0;
    int slack_num = 0;
    for(int i=0;i<current_base.size();i++)
    {
        if (!have_artificial[i])
        {
            current_base[i] = variable_num + slack_num;
            slack_num++;
        }
        else
        {
            current_base[i] = variable_num + constraint_num + artificial_num;
            slack_num++;
            artificial_num++;
        }
    }
    
    vector<double> variable_values(variable_num);
    int result_code = simplex(simplex_matrix, current_base, variable_values);

    for (int i = 0; i < current_base.size(); i++)
    {
        if (current_base[i] > constraint_num + variable_num - 1)
        {
            result_code = 3;
        }
    }
    
    switch (result_code)
    {
    case 1:
        cout<<"Bounded solution"<<endl;

        for(int i=0;i<current_base.size();i++)
        {
            if(current_base[i] < variable_num)
            {
                variable_values[current_base[i]] = simplex_matrix[i].at(simplex_matrix[0].size()-1);
            }
        }

        for (int i = 0; i < variable_num; i++)
        {
            cout<<std::fixed<<std::showpoint<<std::setprecision(15)<<variable_values[i]<<' ';
        }
        cout<<endl;
        break;    
    case 2:
        cout<<"Infinity"<<endl;
        break;
    case 3:
        cout<<"No solution"<<endl;
        break;
    default:
        break;
    }

    return 0;
}
