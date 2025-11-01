#include <string>
#include <iostream>
#include <vector>
#include <map>
#include <cassert>

using std::map;
using std::vector;
using std::string;

typedef map<char, int> edges;
typedef vector<edges> trie;

trie build_trie(vector<string> & patterns) {
  trie t;
  int counter = 0;
  
  edges root;
  t.push_back(root);
  counter++;
  
  for(int i=0;i<patterns.size();i++) // traverse all the strings
  {
  	int pres_node = 0;
  	for(int j=0;j<patterns[i].size();j++) // for each letter in the string
  	{
  		auto iter = t[pres_node].find(patterns[i].at(j));
  		if(iter != t[pres_node].end()) // found the letter
  		{
  			pres_node = iter -> second;
		}
		else // the letter haven't been inserted, decliare a new node to store the letter
		{
			t[pres_node].insert(std::make_pair(patterns[i].at(j), counter));
			pres_node = counter;
			counter++;
    		edges temp_edge;
			t.push_back(temp_edge);
		}
	}
  }
  return t;
}

int main() {
  size_t n;
  std::cin >> n;
  vector<string> patterns;
  for (size_t i = 0; i < n; i++) {
    string s;
    std::cin >> s;
    patterns.push_back(s);
  }

  trie t = build_trie(patterns);
  for (size_t i = 0; i < t.size(); ++i) {
    for (const auto & j : t[i]) {
      std::cout << i << "->" << j.second << ":" << j.first << "\n";
    }
  }

  return 0;
}
