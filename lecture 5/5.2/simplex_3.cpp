#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

#define zero 1e-5 
#define M 1e+6 //this is used to implement the big M method
// these are the following procedures:
/*************************************
 * 1. func simplex: the function to implement the simplex algorithm 
 * 2. func find_in_variable: find the in-base variable;
 * 3. func find_out_variable:find the out-base variable;
 * 4. func gaussian: use gaussian elimination to update the simplex matrix;
 ************************************/

int find_in_variable(const vector<vector<double>>& simplex_matrix, const vector<int>& base_variables)
{
    //in_variable is the pivot column, we should find the min non-base variable;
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
    // out_variable is the pivot row, to calculate this, we use the RHS / variable and pick the one with the minium value, so that we can get the tightest bound.
    // this ensures that no constraint will be violated.
    // we don't pick any ratio value that is < 0, because this means that increasing the in_variable will reduce the target function;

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
        cout<<"Ratio: "<<ratio<<endl;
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
    
    /*if(negative_num == simplex_matrix.size()-1)
    {
        return -1;
    }*/

    return min_index;
}

/**functions to test for solutions
 * 1. Optimal test: tests whether the simplex method has already found the optimal solution
 * 2. Unbounded test: tests whether the solution is unbounded
 * 3. No solution test: test whether the final (optimal) solution includes arificial variables
 **/

bool optimal_test(vector<vector<double>>& simplex_matrix)
{
    //this function tests whether the optimal solution is found by examining all the coefficents in the objective function
    //if all the coefficents in the objective function is positive or zero
    //then there is no way of improving the solution

    int objective_func_index = simplex_matrix.size() - 1;
    int positive_counter = 0;
    for (int i = 0; i < simplex_matrix[objective_func_index].size() - 1; i++)
    {
        if(simplex_matrix[objective_func_index].at(i) >= 0)
        {
            positive_counter++;
        }
    }
    cout<<"positive_counter: "<<positive_counter<<endl;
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
    //this function tests whether the original problem is unbounded by examining the coefficents of all the constraints in the pivot column
    //if all of them is nonpositive, then the pivot variable can be improved by any rate, lead to the question is unbounded
    //***This test should EXCLUDE the objective function row;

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
        cout<<pivot_column<<endl;
        return true;
    }
    else
    {
        return false;
    }
}

/**auxiliary functions for gaussian**
 * 1. func scale: to scale a row, make the pivot variable 1;
 * 2. func subtract: to subtract one row from another in order to make the main variable on other lines 0;
************************************/

void scale(vector<vector<double>>& matrix, int row_index, double scale_num)
{
    // scale_num is actually the value of the pivot variable
    for (int i = 0; i < matrix[row_index].size(); i++)
    {
        matrix[row_index].at(i) /= scale_num;
    }
}

void substract(vector<vector<double>>& matrix, int row_index_1, int pivot_row, double muti)
{
    /****
     * row_index_1 is some non-pivot row;
     * row_index_2 is the pivot row;
     * muti is actually the value of the pivot column value in row_index_1 / pivot_row;
    ****/
    
    for (int i = 0; i < matrix[row_index_1].size(); i++)
    {
        matrix[row_index_1].at(i) -= matrix[pivot_row].at(i) * muti;
    }
    
}

void gaussian(vector<vector<double>>& simplex_matrix, int pivot_column, int pivot_row)
{
    /**
     * this function should make the pivot column value in the pivot row 1 and in other rows 0;
     * to do this, use the scale function to scale the pivot row to make the pivot column value 1;
     * then, use subtract function to make the pivot column in other rows 0;
    **/

    //after this step, the pivot value is 1;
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
    //this function uses the previous functions to implement the simplex algorithm

    while (true)
    {
        cout<<"----------------------"<<endl;
        cout<<"current_base: ";
        for (size_t i = 0; i < current_base.size(); i++)
        {
            cout<<current_base[i]<<' ';
        }
        cout<<endl;
        for(int i=0;i<simplex_matrix.size();i++)
        {
            for(int j=0;j<simplex_matrix[i].size();j++)
            {
                cout<<std::setw(10)<<simplex_matrix[i][j]<<' ';
            }
            cout<<endl;
        }
        cout<<endl;

        int in_variable;
        int out_variable;

        if(optimal_test(simplex_matrix))
        {
            cout<<"return code = 1"<<endl;
            return 1;
            //this means that we have already found a optimal solution
        }
        in_variable = find_in_variable(simplex_matrix, current_base);

        cout<<"in_variable: "<<in_variable<<endl;

        if(unbounded_test(simplex_matrix, in_variable))
        {
            cout<<"return code = 2"<<endl;
            return 2;
            //this means that the problem is unbounded
        }
        out_variable = find_out_variable(simplex_matrix, in_variable);
        
        
        cout<<"out_variable: "<<out_variable<<endl;
        //variable_values[in_variable] = simplex_matrix[out_variable].at(simplex_matrix[out_variable].size() - 1) / simplex_matrix[out_variable].at(in_variable);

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
    // plus (constraint num* 2) for relax variables and artificial variables, plus 1 for RHS value;
    // plus 1 for target function;

    // store the constraints
    for(int i=0;i<constraint_num;i++)
    {
        for(int j=0;j<variable_num;j++)
        {
            cin>>simplex_matrix[i][j];
        }
    }

    //store the RHS
    int last_column = simplex_matrix[0].size() - 1;
    for(int i=0;i<constraint_num;i++)
    {
        cin>>simplex_matrix[i][last_column]; // the last column
    }

    //store the objective function and the last row
    for(int i=0;i<variable_num;i++)
    {
        int temp_var;
        cin>>temp_var; 
        simplex_matrix[simplex_matrix.size() - 1][i] = -temp_var;
    }
    //simplex_matrix[simplex_matrix.size() - 1][0] = 1;

    //add the slack variables
    for(int i=0;i<constraint_num;i++)
    {
        simplex_matrix[i][variable_num + i] = 1;
    }
    
    //add the artifical variables
    //artificial variables should only be added when the RHS value is negative, leading the constraint to be a >= constraint
    int objective_function_index = simplex_matrix.size() - 1;
    vector<bool> have_artificial(simplex_matrix.size(), false);

    for (int i = 0; i < simplex_matrix.size() - 1; i++)
    {
        int RHS_index = simplex_matrix[0].size()-1;
        if (simplex_matrix[i].at(RHS_index) < 0)
        {
            //this means we need to add the artificial variable
            for (size_t j = 0; j < simplex_matrix[i].size(); j++)
            {
                simplex_matrix[i].at(j) *= -1;
            }
            
            augmented_variable_num++;
            //cout<<augmented_variable_num - 1<<endl;
            simplex_matrix[i].at(augmented_variable_num - 1) = 1;
            have_artificial[i] = true;
            //add a big M in the objective function as penalty.
            simplex_matrix[objective_function_index].at(augmented_variable_num - 1) = M;
            //gaussian(simplex_matrix, augmented_variable_num - 1, objective_function_index);
            for (size_t i = 0; i < simplex_matrix.size(); i++)
    {
        for (size_t j = 0; j < simplex_matrix[i].size(); j++)
        {
            cout<<std::setw(10)<<simplex_matrix[i].at(j)<<' ';
        }
        cout<<endl;
    }
    cout<<endl<<endl;
            substract(simplex_matrix, objective_function_index, i, M);
        }
    }

    vector<int> current_base(constraint_num); // this vector stores the current base variable's index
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
            artificial_num++;
            slack_num++;
        }
    }
    
    cout<<"current base:";
    for (size_t i = 0; i < current_base.size(); i++)
    {
        cout<<current_base[i]<<' ';
    }
    cout<<endl;

    /*for (size_t i = 0; i < simplex_matrix.size(); i++)
    {
        for (size_t j = 0; j < simplex_matrix[i].size(); j++)
        {
            cout<<std::setw(10)<<simplex_matrix[i].at(j)<<' ';
        }
        cout<<endl;
    }
    cout<<endl<<endl;*/

    vector<double> variable_values(variable_num);
    int result_code = simplex(simplex_matrix, current_base, variable_values);
    
    for (int i = 0; i < current_base.size(); i++)
    {
        if (current_base[i] > constraint_num + variable_num - 1)
        {
            result_code = 3;
        }
    }
    
    for (int i = 0; i < current_base.size(); i++)
    {
        cout<<current_base[i]<<' ';
    }
    switch (result_code)
    {
    case 1:
        cout<<"Bounded solution"<<endl;

        /*for(int i=0;i<current_base.size();i++)
        {
            if(current_base[i] < variable_num)
            {
                variable_values[current_base[i]] = simplex_matrix[i].at(simplex_matrix[0].size()-1);
            }
        }*/
        /*for(int i=0;i<current_base.size();i++)
        {
            if(current_base[i] <= variable_num)
            {
                cout<<std::fixed<<std::showpoint<<std::setprecision(15)<<simplex_matrix[i].at(simplex_matrix[0].size()-1)<<' ';
            }
        }*/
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