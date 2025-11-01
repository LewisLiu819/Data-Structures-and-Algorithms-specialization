#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cassert>

using std::cin;
using std::cout;
using std::endl;
using std::map;
using std::string;
using std::vector;

void build_suffix_trie(const string& str, vector<map<char, int>>& trie)
{
	trie.push_back(map<char, int>());
	for(int i=0;i<str.size();i++)
	{
		string sub_str = str.substr(i, str.size()-i);
		int pres_node = 0;
		for(int j=0;j<sub_str.size();j++)
		{	
			map<char, int>::iterator iter = trie[pres_node].find(sub_str[j]);
			if(iter == trie[pres_node].end()) // not found
			{
				trie[pres_node].insert(std::make_pair(sub_str[j], trie.size()));
				pres_node = trie.size();
				trie.push_back(map<char, int>());
			}
			else if(iter != trie[pres_node].end())
			{
				pres_node = iter->second;
			}
		}
	}
}

void compress(const string& text, const vector<map<char, int>>& trie, string str, int pres_node, vector<string>& result)
{
	auto iter = trie[pres_node].begin();
	
	//cout<<str<<endl;
	if(trie[pres_node].size() > 1 )
	{
		result.push_back(str);
		str.clear();
	}
	else if(trie[pres_node].size() == 0)
	{
		result.push_back(str);
		str.clear();
	}
	
	for(int i=0;i<trie[pres_node].size();i++)
	{
		char label = iter -> first;
		int end_index = iter -> second;
		compress(text, trie, str + label, end_index, result);
		iter++;
	}
}

vector<string> ComputeSuffixTreeEdges(const string& text) {
  vector<string> result;
  vector<map<char, int>> trie;
  build_suffix_trie(text, trie);
  string str;
  compress(text, trie, str, 0, result);
  return result;
}

int main() {
  string text;
  cin >> text;
  vector<string> edges = ComputeSuffixTreeEdges(text);
  for (int i = 0; i < edges.size(); ++i) {
    cout << edges[i] << endl;
  }
  
  //build_suffix_trie(text);
  return 0;
}
