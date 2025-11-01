#include <algorithm>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>

using std::vector;
using std::string;

string largest_number(vector<int> a) {
  string result;
  
  for(int i=0;i<a.size();i++)
  {
  	if(a[i] >= 10)
  	{
  		a.push_back(a[i]/10);
  		a.push_back(a[i]%10);
  		a.erase(a.begin()+i);
  		i--;
	}
  }
  
  while(!a.empty())
  {
  	int maxNumber = -1, maxIndex = -1;
  	
	for(int i=0;i<a.size();i++)
  	{
  	  if(a[i] > maxNumber)
  	  {
  		maxNumber = a[i];
  		maxIndex = i;
	  }
	}
	
	/*std::stringstream ret;
	ret<<maxNumber;
	ret>>result;*/
	result += std::to_string(maxNumber);
	a.erase(a.begin()+maxIndex);
  }
  
  return result;
}

int main() {
  int n;
  std::cin >> n;
  int temp;
  vector<int> a;
  for (size_t i = 0; i < n; i++) {
    std::cin >> temp;
    a.push_back(temp);
  }
  std::cout << largest_number(a);
}
