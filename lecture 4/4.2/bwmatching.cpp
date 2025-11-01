#include <algorithm>
#include <cstdio>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <cassert>

using std::cin;
using std::istringstream;
using std::map;
using std::string;
using std::vector;

const int INF = 0x3f3f3f3f;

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

void PreprocessBWT(const string& bwt, string& first_column, int first_occurence[5], vector<int>& occurences) 
{
  
}

int CountOccurrences(const string& pattern, const string& bwt, int first_occurence[5], vector<int>& occurences) 
{

int count[5] = {0,0,0,0,0};
  string first_column = bwt;
  std::sort(first_column.begin(), first_column.end(), std::less<int>());
  occurences.resize(bwt.size());
  
  for(int i=0;i<first_column.size();i++)
  {
  	int letter_index = letter_to_index(first_column[i]);
  	if(i < first_occurence[letter_index])
  	{
  		first_occurence[letter_index] = i;
	}
  }
  
  for(int i=0;i<bwt.size();i++)
  {
  	int letter_index = letter_to_index(bwt[i]);
  	count[letter_index]++;
  	occurences[i] = count[letter_index] - 1;
  }
  
  int start_index = 0;
  int end_index = bwt.end();
  vector<int> matches;
  int match;
   
  for(int i=pattern.size()-1;i>=1;i++)
  {
  	int letter_index = letter_to_index(pattern[i]);
  	
  	start_index = first_occurence[letter_index];
  	end_index = start_index + count[letter_index];
  	
  	for(int j=start_index;j<=end_index;j++)
  	{
  		if()
	}
  }
  
  return 0;  
}

int main() 
{
  string bwt;
  cin >> bwt;
  int pattern_count;
  cin >> pattern_count;
  int first_occurence[5] = {INF, INF, INF, INF, INF};
  vector<int> occurences;
  PreprocessBWT(bwt, first_occurence, occurences);
  /*for(int i=0;i<5;i++)
  {
  	std::cout<<first_occurence[i]<<' ';
  }
  std::cout<<std::endl;
  
  for(int i=0;i<occurences.size();i++)
  {
  	std::cout<<occurences[i]<<' ';
  }
  std::cout<<std::endl;*/
  
  /*for (int pi = 0; pi < pattern_count; pi++) {
    string pattern;
    cin >> pattern;
    int occ_count = CountOccurrences(pattern, bwt, starts, occ_count_before);
    printf("%d ", occ_count);
  }
  printf("\n");*/
  return 0;
}
