#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::vector;

string counting_sort(const vector<string>& unsorted)
{
	string result;
	int appear_num[5] = {0,0,0,0,0};
	
	for(int i=0;i<unsorted.size();i++)
	{
		
	}
}

string BWT(const string& text) {
  string result = "";
  vector<string> temp_vec;
  
  string t = text;
  for(int i=0;i<text.size();i++)
  {
  	char temp = t[0];
  	t.erase(t.begin());
  	t += temp;
  	temp_vec.push_back(t);
  }
  
  //result = couting_sort(temp_vec);
  std::sort(temp_vec.begin(), temp_vec.end());
  
  for(int i=0;i<temp_vec.size();i++)
  {
  	result += temp_vec[i][temp_vec.size()-1];
  	//result.push_back(*temp_vec[i].end());
  }
  
  return result;
}

int main() {
  string text;
  cin >> text;
  cout << BWT(text) << endl;
  return 0;
}
