#include <iostream>
#include <vector>

using std::vector;

vector<int> optimal_summands(int n) {
  vector<int> summands;
  //write your code here
  int i = 1, remain = n;
  while(remain != 0)
  {
  	if(i + (i+1) <= remain)
  	{
  		summands.push_back(i);
		remain -= i; 
	  }
	else
	{
		summands.push_back(remain);
		remain = 0;	
	}
	i++;
  }
  
  return summands;
}

int main() {
  int n;
  std::cin >> n;
  vector<int> summands = optimal_summands(n);
  std::cout << summands.size() << '\n';
  for (size_t i = 0; i < summands.size(); ++i) {
    std::cout << summands[i] << ' ';
  }
}
