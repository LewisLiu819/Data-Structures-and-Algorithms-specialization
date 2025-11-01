#include <iostream>
#include <vector>

using std::vector;

int partition3(vector<int> &A) {
  //write your code here
  int value;
  for(int i=0;i<A.size();i++)
  {
  	value += A.at(i);
  }
  //value /= 3;
  if(value % 3 == 0)
  {
  	value /= 3;
  }
  else
  {
  	return 0;
  }
  
  int values[A.size() + 1][value + 1];
  for(int i=0;i<A.size() + 1;i++)
  {
  	values[i][0] = 0;
  }
  for(int i=0;i<value + 1;i++)
  {
  	values[0][i] = 0;
  }
  
  int counter = 0;
  for(int q=0;q<3;q++)
  {
    for(int i=1;i<A.size()+1;i++)
  	{
  		for(int j=1;j<value+1;j++)
  		{
  			values[i][j] = values[i-1][j];
  			
  			if(A.at(i-1) <= j)
  			{
  				int temp = values[i-1][j-A.at(i-1)] + A.at(i-1);
  					
 	 			//values[i][j] = std::max(values[i][j], temp);
 				values[i][j] = temp;
			}
			if(values[i][j] == value)
			{
				counter++;
				int index = i;
				while(values[index][j] != 0)
				{
					//A.erase(A.begin() + index);
					index--;
				}
			}
		}
 	}
  } 
  
  
  /*for(int i=0;i<A.size()+1;i++)
  {
  	for(int j=0;j<value+1;j++)
  	{
  		std::cout<<values[i][j]<<' ';
	}
	std::cout<<std::endl;
  }*/
  //std::cout<<values[A.size()][value];
  
  if(counter >= 3)
  {
  	return 1;
  }
  else
  {
  	return 0;
  }
}

int main() {
  int n;
  std::cin >> n;
  vector<int> A(n);
  for (size_t i = 0; i < A.size(); ++i) {
    std::cin >> A[i];
  }
  std::cout << partition3(A) << '\n';
}
