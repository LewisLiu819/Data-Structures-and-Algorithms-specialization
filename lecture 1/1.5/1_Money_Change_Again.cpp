#include <iostream>
#include <vector>
#include <limits>

using std::vector;

int get_change(int money) {

  vector<int> coins(3);
  coins = {1,3,4};
  vector<int> result(money+1);
  int temp;
  
  result.at(0) = 0;
  for(int i=1;i<=money;i++)
  {
  	result.at(i) = 999;
  	for(int m=0;m<coins.size();m++)
  	{
  		//int temp = resault.at(m);
  		if(coins.at(m) <= i)
  		{
  			temp = result.at(i - coins.at(m)) + 1;
  			
  			if(temp < result.at(i))
  			{
  				result.at(i) = temp;
			}
		}
	}
  }
  
  return result.at(money);
}

int main() {
  int m;
  std::cin >> m;
  std::cout << get_change(m) << '\n';
}
