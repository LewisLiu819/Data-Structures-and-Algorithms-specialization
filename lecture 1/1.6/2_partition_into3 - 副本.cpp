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
  
  int flag;
  
  for(int i=0;i<)
  }
  
  //std::cout<<values[A.size()][value];
  
  if(values[A.size()][value] == value)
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
