#include <iostream>
#include <string>
#include <limits>
#include <algorithm>

using std::string;

int edit_distance(const string &str1, const string &str2) {
  //write your code here
  //const int length = str1.size();
  //const int width = str2.size();
  int arr[str1.size()+1][str2.size()+1];
  
  arr[0][0] = 0;
  for(int i=1;i<str1.size() + 1;i++)
  {
  	arr[i][0] = i;
  } 
  
  for(int j=1;j<str2.size() + 1;j++)
  {
  	arr[0][j] = j;
  }
  
  int temp;
  int deletion, insertion, replacement, match;
  for(int i=1;i<str1.size() + 1;i++)
  {
  		
  		for(int j=1;j<str2.size() + 1;j++)
  		{
		  	arr[i][j] = 999;
			temp = 0;
  			deletion = arr[i-1][j] + 1;
  			insertion = arr[i][j-1] + 1;
  			replacement = arr[i-1][j-1] + 1;
  			//temp = min(arr[i-1][j] + 1, arr[])
  			arr[i][j] = std::min(replacement, std::min(deletion, insertion));
			
			if(str1[i-1] == str2[j-1])
			{
				match = arr[i-1][j-1];
				
				if(match < arr[i][j])
				{
					arr[i][j] = match;
				}
			}
			
			/*std::cout<<"i: "<<i<<" j: "<<j<<" value: "<<arr[i][j]<<std::endl;
if(arr[i][j] == deletion)
{
	std::cout<<"deletion"<<std::endl;
}
	else if(arr[i][j] == insertion)
{
	std::cout<<"insertion"<<std::endl;
}
	else if(arr[i][j] == replacement)
{
	std::cout<<"replacement"<<std::endl;
}
	else if(arr[i][j] == match)
{
	std::cout<<"match"<<std::endl;
}
std::cout<<std::endl;*/
		}
  }
  return arr[str1.size()][str2.size()];
  
}

int main() {
  string str1;
  string str2;
  std::cin >> str1 >> str2;
  std::cout << edit_distance(str1, str2) << std::endl;
  return 0;
}






