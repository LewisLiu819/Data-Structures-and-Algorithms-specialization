#include <iostream>
#include <cassert>
#include <string>
#include <vector>

using std::vector;
using std::string;
using std::max;
using std::min;

//int Max, Min;
//int INF = 0x3f3f3f3f;
int INF = 9999;

long long eval(long long a, long long b, char op) {
  if (op == '*') {
    return a * b;
  } else if (op == '+') {
    return a + b;
  } else if (op == '-') {
    return a - b;
  } else {
    assert(0);
  }
}

long long get_maximum_value(const string& numbers, const string& operators) {
  //write your code here
  //int i, j;
  const int size = numbers.size();
  long long int m[size][size], M[size][size];
  
  for(int i=0;i<size;i++)
  {
  	for(int j=0;j<size;j++)
  	{
  		m[i][j] = 0;
  		M[i][j] = 0;
	}
  }
  
  for(int i=0;i<numbers.size();i++)
  {
  	 m[i][i] = numbers[i] - '0';
  	 M[i][i] = numbers[i] - '0';
  }
  
  for(int length = 1; length <= size - 1; length++)
  {
      for(int start = 0; start < size-length; start++)
      {
          long long int max = -INF, min = INF;
          int end = start + length;
          for(int pivot = start; pivot <= end - 1; pivot++)
          {
          	  long long int a = eval(m[start][pivot], m[pivot + 1][end], operators[pivot]);
          	  long long int b = eval(m[start][pivot], M[pivot + 1][end], operators[pivot]);
          	  long long int c = eval(M[start][pivot], m[pivot + 1][end], operators[pivot]);
          	  long long int d = eval(M[start][pivot], M[pivot + 1][end], operators[pivot]);
          	  
          	  max = std::max(max, std::max(std::max(a,b), std::max(c,d)));
          	  min = std::min(min, std::min(std::min(a,b), std::min(c,d)));
		  }
		  m[start][end] = min;
		  M[start][end] = max;
	  }
  }
  
  /*for(int i=0;i<size;i++)
  {
  	for(int j=0;j<size;j++)
  	{
  		std::cout<<M[i][j]<<' ';
  		//M[i][j] = 0;
	}
	std::cout<<std::endl;
  }*/
  
  return M[0][size-1];
}

/*void Min_Max(int i, int j, int numbers [][])
{
	
}*/

int main() {
  string s;
  std::cin >> s;
  string operators, numbers;
  
  for(int i=0;i<s.size();i++)
  {
  	if('0'<=s[i] && s[i]<='9')
  	{
  		numbers += s[i];
	}
	else
	{
		operators += s[i];
	}
  }
  
  //std::cout<<static_cast<int>('+')<<' '<<static_cast<int>('0')<<' '<<static_cast<int>('9')<<std::endl;
  //std::cout<<operators<<std::endl;
  //std::cout<<numbers<<std::endl;
  std::cout << get_maximum_value(numbers, operators) << '\n';
  
  return 0;
}
