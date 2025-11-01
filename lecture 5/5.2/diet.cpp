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
	
	if(std::abs(pres_value - prev_value) < 1e-10)
	{
	    return true;
	}
	else if(pres_value < prev_value)
	{
		return false;
	}
	else
	{
		prev_value = pres_value;
		return true;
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

void Gaussian_Elimination(vector<vector<double>> matrix)
{
	int pres_variable = 0;
	for(int pres_equation = 0;pres_equation<matrix.size();pres_equation++)
	{
		double pres_number = matrix[pres_equation].at(pres_variable);
		
		int change_index = pres_equation;
		while(pres_number == 0 && change_index < matrix.size())
		{
			change_index++;
			if(change_index < matrix.size())
			{
				pres_number = matrix[pres_equation].at(change_index);
			}
		}
		
		if(change_index >= matrix.size())
		{
			continue;
		}
		
		swap_equations(matrix, change_index, pres_equation);
		scale(matrix, pres_equation, matrix[pres_equation].at(pres_variable));
		
		for(int i=0;i<matrix.size();i++)
		{
			double muti = matrix[i].at(pres_variable); // matrix[pres_equation].at(pres_variable);
			
			if(i == pres_equation)
			{
				continue;
			}
			
			subtract(matrix, i, pres_equation, muti);
		}
		
		pres_variable++;
	}
	
	for(int i=0;i<matrix.size();i++)
	{
		int num_of_zero = 0;
		for(int j=0;j<matrix[i].size()-1;j++)
		{
			if(matrix[i].at(j) == 0)
			{
				num_of_zero++;
			}
		}
		if(num_of_zero == matrix[i].size()-1 && matrix[i].at(matrix[i].size()-1) != 0)
		{
			cout<<"No solution"<<endl;
			exit(0);
		}
	}

	int variable_num = matrix[0].size()-1;
    //int rank = 0;
    
    for(int i=0;i<variable_num;i++)
	{
		int num_of_zero = 0;
		for(int j=0;j<matrix.size();j++)
		{
			if(matrix[j].at(i) == 0)
			{
				num_of_zero++;
			}
		}
		//cout<<num_of_zero<<endl;
		if(num_of_zero == matrix.size())
		{
			cout<<"Infinity"<<endl;
			exit(0);
		}
	}
}

int main()
{
	int restriction_num,variable_num;
	cin>>restriction_num>>variable_num;
	vector< vector<double>> restriction_matrix(restriction_num, vector<double>(variable_num + 1));
	
	//store the restrictions;
	for(int i=0;i<restriction_num;i++)
	{
		for(int j=0;j<variable_num;j++)
		{
			cin>>restriction_matrix[i].at(j);
		}
	}
	
	//store result;
	for(int i=0;i<restriction_num;i++)
	{
		cin>>restriction_matrix[i].at(variable_num);
	}
	
	//store pleasure num;
	vector<double> pleasure_num(variable_num);
	for(int i=0;i<variable_num;i++)
	{
		cin>>pleasure_num[i];
	}
	
	//this step checks whether the solution is infinite;
	if(restriction_num < variable_num)
	{
		cout<<"Infinity"<<endl;
		return 0;
	}
	
	//this step checks whether there is a solution
	Gaussian_Elimination(restriction_matrix);
	
	vector<double> variable_value(variable_num);
	double pres_result = 0;

	for(int pres_variable=0;pres_variable<variable_num;pres_variable++)
	{
		while(true)
		{
			variable_value[pres_variable]++;
			
			if(!check_if_better(restriction_matrix, variable_value, pleasure_num, pres_result))
			{
				variable_value[pres_variable]--; //this means that the new value is invalid or isn't better than the old value, we cancel the adding step;
				break;
			}
		}
	}
	
	//define another matrix to store the changed values and for Gaussian_Elimination
	
	cout<<std::fixed<<std::showpoint<<std::setprecision(15);
	cout<<"Bounded solution"<<endl;
	for(int i=0;i<variable_value.size();i++)
	{
		cout<<variable_value[i]<<' ';
	}
	cout<<endl;
	
	return 0;
}
