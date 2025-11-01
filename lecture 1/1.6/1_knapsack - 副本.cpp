#include <iostream>
#include <vector>

using std::vector;

int optimal_weight(int W, const vector<int> &w) {
  //write your code here
  static long long values[301][10001];
  
  //int size1 = w.size()+1;
  //int size2 = W+1;
  //vector<vector<int>(size1)>values (size2); 
  long long value;
  for(int i=0;i<W+1;i++)
  {
  	values[0][i] = 0;
  }
  
  for(int i=0;i<w.size()+1;i++)
  {
  	values[i][0] = 0;
  }
  
	for(int i = 1; i < w.size() + 1; i++)
	{
		for(int j = 1; j < W + 1; j++)
		{
			values[i][j] = values[i-1][j];
			
			if(w.at(i-1) <= j)
			{
				value = values[i-1][j-w.at(i-1)] + w.at(i-1);
				//values[i][j] = std::max(values[i][j], value);
				if(values[i][j] < value)
				{
					values[i][j] = value;
				}		  			
			}
		}
	}
  	
  	/*for(int i=0;i<w.size()+1;i++)
  	{
  		for(int j=0;j<W+1;j++)
  		{
  			std::cout<<values[i][j]<<' ';
		  }
		  std::cout<<std::endl;
	}*/
  	
  	return values[w.size()][W];
}

int main() {
  int n, W;
  std::cin >> W >> n;
  vector<int> w(n);
  for (int i = 0; i < n; i++) {
    std::cin >> w[i];
  }
  std::cout << optimal_weight(W, w) << '\n';
}
