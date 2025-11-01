#include <iostream>
#include <vector>
#include <algorithm>

using std::vector;

vector<int> lcs2(vector<int>& a, vector<int>& b)
{
	vector<int> resault;
	int numbers[a.size()+1][b.size()+1];
	int pointers[a.size()+1][b.size()+1];
	numbers[0][0] = 0;
	pointers[0][0] = 0;
	
	int i,j;
	for(i=1;i<=a.size();i++)
	{
		numbers[i][0] = 0;
		pointers[i][0] = 1;
	}
	for(i=1;i<=b.size();i++)
	{
		numbers[0][i] = 0;
		pointers[0][i] = 2;
	}
	
	//int insertion, deletion, replacement, match;
	for(i=1;i<=a.size();i++)
	{
		for(j=1;j<=b.size();j++)
		{
			if(a[i-1] == b[j-1])
			{
				numbers[i][j] = numbers[i-1][j-1] + 1;
				pointers[i][j] = 3;
			}
			else
			{
				if(numbers[i-1][j] == numbers[i][j-1])
				{
					//std::cout<<"a"<<std::endl;
					if(a[i-1] > b[j-1])
					{
						numbers[i][j] = numbers[i-1][j];
						pointers[i][j] = 1;
					}
					else
					{
						numbers[i][j] = numbers[i][j-1];
						pointers[i][j] = 2;
					}
				}
				else
				{
					numbers[i][j] = std::max(numbers[i-1][j], numbers[i][j-1]);
				
					if(numbers[i][j] == numbers[i-1][j])
					{
						pointers[i][j] = 1;
					}
					else
					{
						pointers[i][j] = 2;
					}
				}
			}
		}
	}
	
	//std::cout<<"num: "<<numbers[a.size()][b.size()]<<std::endl;
	
	i=a.size();
	j=b.size();
	while(pointers[i][j] != 0 && i >= 0 && j >= 0)
	{
		switch(pointers[i][j])
		{
			case 1:{
				i--;
				break;
			}
			case 2:{
				j--;
				break;
			}
			case 3:{
				i--;
				j--;
				//resault.push_back(a[i]);
				break;
			}
		}
	}
	
	std::reverse(resault.begin(), resault.end());
	return resault;
}

int lcs3(vector<int> &a, vector<int> &b, vector<int> &c) {
  //write your code here
  vector<int> min1 = lcs2(a,b);
  vector<int> min2 = lcs2(a,c);
  vector<int> min3 = lcs2(min1, min2);
  //vector<int> min2 = lcs2(min1, c);
  for(int i=0;i<min1.size();i++)
  {
  	std::cout<<min1.at(i)<<' ';
  }
  std::cout<<std::endl;
  for(int i=0;i<min2.size();i++)
  {
  	std::cout<<min2.at(i)<<' ';
  }
  std::cout<<std::endl;
  return min3.size();
  //return std::min(std::min(a.size(), b.size()), c.size());
}

int main() {
  size_t an;
  std::cin >> an;
  vector<int> a(an);
  for (size_t i = 0; i < an; i++) {
    std::cin >> a[i];
  }
  size_t bn;
  std::cin >> bn;
  vector<int> b(bn);
  for (size_t i = 0; i < bn; i++) {
    std::cin >> b[i];
  }
  size_t cn;
  std::cin >> cn;
  vector<int> c(cn);
  for (size_t i = 0; i < cn; i++) {
    std::cin >> c[i];
  }
  std::cout << lcs3(a, b, c) << std::endl;
}




/*if(insertion <= deletion)
			{
				if(insertion <= replacement)
				{
					numbers[i][j] = insertion;
					pointers[i][j] = 1;
				}
				else
				{
					numbers[i][j] = replacement;
					pointers[i][j] = 2;
				}
			}
			else
			{
				if(deletion <= replacement)
			}*/
