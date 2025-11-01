#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <functional>

using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::vector;

int letter_to_index(char letter)
{
	switch(letter)
	{
		case '$': return 0;
		case 'A': return 1;
		case 'C': return 2;
		case 'G': return 3;
		case 'T': return 4;
		default : assert(false);
	}
} 

const int INF = 0x3f3f3f3f;

string InverseBWT(string bwt) {
  string text = "";
  string first_column = bwt;
  sort(first_column.begin(), first_column.end(), std::less<int>());
  int count[5] = {0,0,0,0,0};
  int first_occurence[5] = {INF, INF, INF, INF, INF};
  vector<int> indecies;
  indecies.resize(bwt.size());
    
  int pres_index = 0;
  
  for(int i=0;i<bwt.size();i++)
  {
  	int letter_index = letter_to_index(bwt[i]);
  	
  	count[letter_index]++;
  	indecies[i] = count[letter_index] - 1;
  }
  
  for(int i=0;i<first_column.size();i++)
  {
  	int letter_index = letter_to_index(first_column[i]);
  	if(first_occurence[letter_index] > i)
  	{
  		first_occurence[letter_index] = i;
	}
  }
  
  while(text.size() != bwt.size())
  {
  	char pres_letter = bwt[pres_index];
    text += pres_letter;
    pres_index = first_occurence[letter_to_index(pres_letter)] + indecies[pres_index];
  }
  
  text.pop_back();
  string text_2;
  for(int i=text.size()-1;i>=0;i--)
  {
  	text_2 += text[i];
  }
  text_2.push_back('$');
  return text_2;
}

int main() {
  string bwt;
  cin >> bwt;
  cout << InverseBWT(bwt) << endl;
  return 0;
}
