#include <iostream>
#include <cassert>
#include <vector>

using std::vector;

int binary_search(const vector<int> &a, int x, int left, int right) {
  
  if(left > right)
  {
  	return -1;
  }
  //int left = 0, right = a.size();
  int i= (left+right)/2;
  
  	if(a[i] == x)
    {
  	 /*while(a[i-1] == x && i >= 0)
  	 {
   		i--;
	 }
	 return i;*/
	 if(a[i-1] != x)
	 {
	 	return i;
	 }
	 else
	 {
	 	binary_search(a, x, left, i-1);
	 }
	 
	 //binary_search(a,x,left,i-1);
    }
    else if(a[i] < x)
	{
		binary_search(a,x,i+1,right);
	}
	else if(a[i] > x)
	{
		//right = i - 1;
		binary_search(a,x,left,i-1);
	}
  //return i;
}

int linear_search(const vector<int> &a, int x) {
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i] == x) return i;
  }
  return -1;
}

int main() {
  int n;
  std::cin >> n;
  vector<int> a(n);
  for (size_t i = 0; i < a.size(); i++) {
    std::cin >> a[i];
  }
  int m;
  std::cin >> m;
  vector<int> b(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> b[i];
  }
  for (int i = 0; i < m; ++i) {
    //replace with the call to binary_search when implemented
    std::cout << binary_search(a, b[i], 0, a.size()) << ' ';
  }
}
