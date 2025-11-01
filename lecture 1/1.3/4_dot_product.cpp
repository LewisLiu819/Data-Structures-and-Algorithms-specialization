#include <algorithm>
#include <iostream>
#include <vector>

using std::vector;

long long max_dot_product(vector<int> a, vector<int> b) {
  // write your code here
  
  long long result = 0;
  for (size_t j = 0; j < a.size(); j++) 
  {
  	int best_index_a = 0, best_index_b = 0;
  	
  	for(int i=0;i<a.size();i++)
  	{
  		if(a[best_index_a] < a.at(i))
  		{
  			best_index_a = i;
		}
		if(b[best_index_b] < b.at(i))
		{
			best_index_b = i;
		}
	}
    result += ((long long) a[best_index_a] * b[best_index_b]);
    a[best_index_a] = -1;
    b[best_index_b] = -1;
  }
  return result;
}

int main() {
  size_t n;
  std::cin >> n;
  vector<int> a(n), b(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> a[i];
  }
  for (size_t i = 0; i < n; i++) {
    std::cin >> b[i];
  }
  std::cout << max_dot_product(a, b) << std::endl;
}
