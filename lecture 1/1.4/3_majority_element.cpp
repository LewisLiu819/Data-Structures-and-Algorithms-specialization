#include <algorithm>
#include <iostream>
#include <vector>

using std::vector;

int get_majority_element(vector<int> &a, int left, int right) {
  
  int temp=1, max=0;
  sort(a.begin(),a.end());
  
  
  for(int i=0;i<a.size();i++)
  {
  	if(a[i] == a[i+1])
  	{
  		temp++;
		if(temp > max)
		{
			max = temp;
		}
	}
	else
	{
		temp = 0;
	}
  }
  
  if(max > a.size() / 2)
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
  vector<int> a(n);
  for (size_t i = 0; i < a.size(); ++i) {
    std::cin >> a[i];
  }
  //std::cout << (get_majority_element(a, 0, a.size()) != -1) << '\n';
  std::cout<<get_majority_element(a,0,a.size())<<'\n';
}
