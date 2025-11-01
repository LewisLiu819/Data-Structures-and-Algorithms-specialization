#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

using std::vector;

/*vector<int> optimal_sequence(int n) {
  std::vector<int> sequence;
  while (n >= 1) {
    sequence.push_back(n);
    if (n % 3 == 0) {
      n /= 3;
    } else if (n % 2 == 0) {
      n /= 2;
    } else {
      n = n - 1;
    }
  }
  reverse(sequence.begin(), sequence.end());
  return sequence;
}*/

vector<int> optimal_sequence(int n)
//int optimal_sequence(int n)
{
	//vector<int> optimal();
	vector<int> numbers(n + 1);
	vector<int> pointer(n + 1);
	int temp,num;
	
	numbers.at(1) = 0;
	for(int i=2;i<=n;i++)
	{
		numbers.at(i) = 999;
		
		numbers.at(i) = numbers.at(i-1) + 1;
		pointer.at(i) = 1;
		
		if(i % 2 == 0)
		{
			temp = numbers.at(i / 2) + 1;
			if(temp < numbers.at(i))
			{
				numbers.at(i) = temp;
				pointer.at(i) = 2;
			}
		}
		if(i % 3 == 0)
		{
			temp = numbers.at(i / 3) + 1;
			if(temp < numbers.at(i))
			{
				numbers.at(i) = temp;
				pointer.at(i) = 3;
			}
		}
	}
	//std::cout<<numbers.at(n)<<std::endl;
	
	int index = n;
	//optimal.push_back(index);
	vector<int> optimal(numbers.at(n) + 1);
	optimal.at(numbers.at(n)) = n;
	for(int i = numbers.at(n) - 1; i>=0; i--)
	{
		switch(pointer.at(index))
		{
			{
				case 1:{
					index -= 1;
					optimal.at(i) = index;
					break;
				}
				case 2:{
					index /= 2;
					optimal.at(i) = index;
					break;
				}
				case 3:{
					index /= 3;
					optimal.at(i) = index;
					break;
				}
			}
		}
	}
	//std::reverse(optimal.begin(),optimal.end());
	return optimal;
}

int main() {
  int n;
  std::cin >> n;
  vector<int> sequence = optimal_sequence(n);
  std::cout << sequence.size() - 1<< std::endl;
  for (size_t i = 0; i < sequence.size(); ++i) {
    std::cout << sequence[i] << " ";
  }
  
  //std::cout<<optimal_sequence(n)<<std::endl;
  
  return 0;
}
