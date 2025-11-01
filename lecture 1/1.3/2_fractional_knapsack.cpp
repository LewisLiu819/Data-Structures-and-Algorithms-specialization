#include <iostream>
#include <vector>

using namespace std;

double get_optimal_value(int capacity, vector<int> weights, vector<int> values) {
	double value = 0.0;
	
	while(capacity > 0)
	{
		int bestItem = 0;
		double maxValue = 0.0;
		int i;
		int W;
		
		for( i=0;i<values.size();i++)
		{
			if(static_cast<double>(values[i]) / weights[i] > maxValue)
			{
				maxValue = static_cast<double>(values[i]) / weights[i];
				bestItem = i;
			}
		}
		
		W = min(capacity, weights[bestItem]);
		value += maxValue * W;
		capacity -= W;
		values[bestItem] = -1;
		
  }

  return value;
}

int main() {
  int n;
  int capacity;
  std::cin >> n >> capacity;
  vector<int> values(n);
  vector<int> weights(n);
  for (int i = 0; i < n; i++) {
    std::cin >> values[i] >> weights[i];
  }

  double optimal_value = get_optimal_value(capacity, weights, values);

  std::cout <<showpoint;
  std::cout.precision(10);
  std::cout << optimal_value << std::endl;
  return 0;
}
