#include <iostream>
#include <vector>
#include <iomanip>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

// these are the following procedures:
/*************************************
 * 1. func simplex: the function to implement the simplex algorithm 
 * 2. func find_in_variable: find the in-base variable;
 * 3. func find_out_variable:find the out-base variable;
 * 4. func gaussian: use gaussian elimination to update the simplex matrix;
 ************************************/

int find_in_variable(const vector<vector<double>>& simplex_matrix, const vector<int>& base_variables)
{
    //this function finds the largest non-base variable and returns its index
    int target_func_index = simplex_matrix.size()-1;
    int max_index = -1;
    double max_value = 1e9;

    //check whether the solution is feasible
    int negative_counter = 0;
    for(int i=0;i<simplex_matrix[target_func_index].size();i++)
    {
        if(simplex_matrix[target_func_index].at(i) >= 0)
        {
            negative_counter++;
        }
    }

    if(negative_counter == simplex_matrix[target_func_index].size())
    {
        return -1;
    }

    for(int i=1;i<simplex_matrix[target_func_index].size();i++)
    {
        if(max_value > simplex_matrix[target_func_index].at(i))
        {
            //this procedure checks whether the variable is already in the base
            for(int j=0;j<base_variables.size();j++)
            {
                if(base_variables[j] == i)
                {
                    cout<<"skip!"<<endl;
                    continue;
                }
            }
            
            max_index = i;
            max_value = simplex_matrix[target_func_index].at(i);
        }
    }

    return max_index;
}

int find_out_variable(const vector<vector<double>>& simplex_matrix, int pivot)
{
    //this function computes the ratio and returns ths index with the min ratio;
    int RHS_index = simplex_matrix[0].size()-1;
    double min_value = 1e9;
    int min_index = 0;
    
    for(int i=0;i<simplex_matrix.size() - 1;i++)
    {
        //to compute ratio, use RHS / pivot_value
        if(simplex_matrix[i][pivot] == 0 || simplex_matrix[i][RHS_index] == 0)
        {
            continue;
        }
        double ratio = simplex_matrix[i][RHS_index] / simplex_matrix[i][pivot];
        if(ratio < 0)
        {
            continue;
        }

        if(ratio < min_value)
        {
            min_value = ratio;
            min_index = i;
        }
    }

    return min_index;
}

/**auxiliary functions for gaussian**
 * 1. func swap: to swap two rows, make the pivot row on top;
 * 2. func scale: to scale a row, make the pivot variable 1;
 * 3. func subtract: to subtract one row from another in order to make the main variable on other lines 0;
************************************/
void swap(vector<vector<double>>& matrix, int row_index_1, int row_index_2)
{
    std::swap(matrix.at(row_index_1), matrix.at(row_index_2));
}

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

void simplex(vector<vector<double>>& simplex_matrix, vector<int>& current_base)
{
    //this function uses the previous functions to implement the simplex algorithm

    int in_variable;
    int out_variable;
    while (true)
    {
        cout<<"mark1"<<endl;
        cout<<std::left;
        
        for(int i=0;i<simplex_matrix.size();i++)
        {
            for(int j=0;j<simplex_matrix[i].size();j++)
            {
                cout<<std::setw(3)<<simplex_matrix[i][j]<<' ';
            }
            cout<<endl;
        }
        //this finds the in_base_variable and the out_base_variable;
        in_variable = find_in_variable(simplex_matrix, current_base);
        cout<<"in_variable: "<<in_variable<<endl;
        if(in_variable == -1)
        {
            break;
        }
        out_variable = find_out_variable(simplex_matrix, in_variable);
        cout<<"out_variable: "<<out_variable<<endl;
        //this updates the base variables
        current_base[out_variable] = in_variable;

        cout<<"current_base: ";
        for(int i=0;i<current_base.size();i++)
        {
            cout<<current_base.at(i)<<' ';
        }
        cout<<endl;

        //the in_variable is actually pivot_column, out_variable is actually pivot_row!
        gaussian(simplex_matrix, in_variable, out_variable);
    }
}

int main()
{
    int variable_num, constraint_num;

    cin>>constraint_num>>variable_num;

    vector<vector<double>>  simplex_matrix(constraint_num + 1, vector<double>(variable_num + constraint_num + 2));
    // plus constraint num for relax variables and plus 2 for RHS value and z(final value of the target function);
    // plus 1 for target function

    // store the constraints
    for(int i=0;i<constraint_num;i++)
    {
        for(int j=1;j<variable_num + 1;j++)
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

    //store the target function and the last row
    for(int i=1;i<variable_num + 1;i++)
    {
        int temp_var;
        cin>>temp_var; 
        simplex_matrix[simplex_matrix.size() - 1][i] = -temp_var;
    }
    simplex_matrix[simplex_matrix.size() - 1][0] = 1;

    //add the relax variables
    for(int i=0;i<constraint_num;i++)
    {
        simplex_matrix[i][variable_num + 1 + i] = 1;
    }
    
    vector<int> current_base(constraint_num); // this vector stores the current base variable's index
    for(int i=0;i<current_base.size();i++)
    {
        current_base[i] = variable_num + 1 + i;
    }

    /*for(int i=0;i<current_base.size();i++)
    {
        cout<<current_base[i]<<' ';
    }*/

    /*cout<<std::left;
    for(int i=0;i<simplex_matrix.size();i++)
    {
        for(int j=0;j<simplex_matrix[i].size();j++)
        {
            cout<<std::setw(3)<<simplex_matrix[i][j]<<' ';
        }
        cout<<endl;
    }*/

    simplex(simplex_matrix, current_base);
    vector<double> variable_values(variable_num);
    
    for (int i = 0; i < current_base.size(); i++)
    {
        cout<<current_base[i]<<' ';
    }

    for(int i=0;i<current_base.size();i++)
    {
        if(current_base[i] <= variable_num)
        {
            variable_values[current_base[i] - 1] = simplex_matrix[i].at(simplex_matrix[0].size()-1);
        }
    }

    for(int i=0;i<variable_values.size();i++)
    {
        cout<<variable_values[i]<<' ';
    }

    return 0;
}