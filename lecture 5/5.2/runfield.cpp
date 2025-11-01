#include <iostream>
#include <vector>
#include <iomanip>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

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

int main()
{
    vector<vector<double>> simplex_matrix = {{0,-1,-1,1,0,0,-1}, {0,1,0,0,1,0,2}, {0,0,1,0,0,1,2}, {-1,-1,2,0,0,0,0}};
    gaussian(simplex_matrix, 2, 0);

    for(int i=0;i<simplex_matrix.size();i++)
    {
        for(int j=0;j<simplex_matrix[i].size();j++)
        {
            cout<<std::setw(3)<<simplex_matrix[i][j];
        }
        cout<<endl;
    }
    cout<<endl;
    gaussian(simplex_matrix, 1, 2);

    for(int i=0;i<simplex_matrix.size();i++)
    {
        for(int j=0;j<simplex_matrix[i].size();j++)
        {
            cout<<std::setw(3)<<simplex_matrix[i][j];
        }
        cout<<endl;
    }
    return 0;
}