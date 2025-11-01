#include <algorithm>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>

using std::vector;
using std::string;

int isBetter(int number, int maxNumber)
{
	string res1,res2;
	
	std::stringstream sst1,sst2;
	
	sst1<<number<<maxNumber;
	sst1>>res1;
	sst2<<maxNumber<<number;
	sst2>>res2;
	
	if(res1 > res2)
	{
		return number;
	}
	else
	{
		return maxNumber;
	}
}

string largest_number(vector<int> a) {
  //write your code here
  string result;
  while(!a.empty())
  {
  	int maxNumber = -1, maxIndex = 0;
  	
	for(int i=0;i<a.size();i++)
  	{
  		maxNumber = isBetter(a[i],maxNumber);
  		if(maxNumber == a[i])
  		{
  			maxIndex = i;
		}
	}
	
	result += std::to_string(maxNumber);
	a.erase(a.begin()+maxIndex);
  }
  return result;
}

int main() {
  int n;
  std::cin >> n;
  vector<int> a(n);
  for (size_t i = 0; i < a.size(); i++) {
    std::cin >> a[i];
  }
  std::cout << largest_number(a);
}
