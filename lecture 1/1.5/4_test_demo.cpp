#include <iostream>
#include <vector>
#include <algorithm>

using std::vector;

int lcs2(vector<int> &a, vector<int> &b) {
  
  int numbers[a.size()+1][b.size()+1];
  int pointer[a.size()+1][b.size()+1]; 
  int i,j;
  
  numbers[0][0] = 0;
  pointer[0][0] = 0;
  for(i=1;i<a.size()+1;i++)
  {
  	numbers[i][0] = i;
  	pointer[i][0] = 1;
  }
  for(i=1;i<b.size()+1;i++)
  {
  	numbers[0][i] = i;
  	pointer[0][i] = 2;
  }
  
int insertion, deletion, replacement, match;
for(i=1;i<a.size()+1;i++)
{
  	for(j=1;j<b.size()+1;j++)
  	{
  		insertion = numbers[i][j-1] + 1;
  		deletion = numbers[i-1][j] + 1;
  		replacement = numbers[i-1][j-1] + 1;
		
		numbers[i][j] = std::min(replacement, std::min(insertion, deletion));
		
		/*if(a[i-1] == b[j-1])
		{
			match = numbers[i-1][j-1];
				
			if(match < numbers[i][j])
			{
				numbers[i][j] = match;
				pointer[i][j] = 4;
			}
		}
		
		if(numbers[i][j] == deletion)
		{
			pointer[i][j] = 1;
		}
		else if(numbers[i][j] == insertion)
		{
			pointer[i][j] = 2;
		}
		else if(numbers[i][j] == replacement)
		{
			pointer[i][j] = 3;
		}*/
		
		if(insertion <= deletion)
		{
			if(insertion <= replacement)
			{
				numbers[i][j] = insertion;
				pointer[i][j] = 2;
			}
			else
			{
				numbers[i][j] = replacement;
				pointer[i][j] = 3;
			}
		}
		else
		{
			if(deletion <= replacement)
			{
				numbers[i][j] = deletion;
				pointer[i][j] = 1;
			}
			else
			{
				numbers[i][j] = replacement;
				pointer[i][j] = 3;
			}
		}
		
		if(a[i-1] == b[j-1])
		{
			match = numbers[i-1][j-1];
				
			if(match < numbers[i][j])
			{
				numbers[i][j] = match;
				pointer[i][j] = 4;
			}
		}
	}
}
	int resault = 0;
	i = a.size();
	j = b.size();
	while(pointer[i][j] != 0 && i >= 0 && j >= 0)
	{
		switch(pointer[i][j]){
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
				break;
			}
			case 4:{
				i--;
				j--;
				resault++;
				break;
			}
		}
	}
	
  return resault;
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
  //vector<int> res = lcs2(a,b);
  
  /*for(int i=0;i<res.size();i++)
  {
  	std::cout<<res[i]<<' ';
  }
  std::cout<<std::endl;*/
  std::cout << lcs2(a, b) << std::endl;
}
