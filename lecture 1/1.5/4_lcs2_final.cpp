#include <iostream>
#include <vector>

using std::vector;

int lcs2(vector<int> &a, vector<int> &b) {
  //write your code here
  int resault = 0;
  int numbers[a.size()+1][b.size()+1];
  numbers[0][0] = 0;
  
  for(int i=1;i<=a.size();i++)
  {
  	numbers[i][0] = 0;
  }
  
  for(int j=1;j<=b.size();j++)
  {
  	numbers[0][j] = 0;
  }
  
  for(int i=1;i<=a.size();i++)
  {
  	for(int j=1;j<=b.size();j++)
  	{
  		if(a.at(i-1) == b.at(j-1))
  		{
  			numbers[i][j] = numbers[i-1][j-1] + 1;
		}
		else
		{
			numbers[i][j] = std::max(numbers[i-1][j], numbers[i][j-1]);
		}
	}
  }
  return numbers[a.size()][b.size()];
}

int main() {
  size_t n;
  std::cin >> n;
  vector<int> a(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> a[i];
  }

  size_t m;
  std::cin >> m;
  vector<int> b(m);
  for (size_t i = 0; i < m; i++) {
    std::cin >> b[i];
  }

  std::cout << lcs2(a, b) << std::endl;
}
