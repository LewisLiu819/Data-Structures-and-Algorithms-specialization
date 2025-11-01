#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <functional>

using namespace std;

const int Letters = 5;
const int NA = -1;

struct Node
{
	int next [Letters];

	Node()
	{
		fill(next, next + Letters, NA);
	}

	bool isLeaf() const
	{
	    return (next[0] == NA && next[1] == NA && next[2] == NA && next[3] == NA && next[4] == NA);
	}
};

int letterToIndex(char letter)
{
	switch(letter)
	{
		case 'A': return 0; break;
		case 'C': return 1; break;
		case 'G': return 2; break;
		case 'T': return 3; break;
		case '$': return 4; break;
		default: assert (false); return -1;
	}
}

/*vector<int> count_height(int pres_height, int pres_node,const vector<Node>& trie)
{
	vector<int> result;
	vector<int> num_count;
	while(!trie[pres_node].isLeaf())
	{
		pres_height++;
		for(int i=0;i<Letters;i++)
		{
			if(trie[pres_node].next[i] != NA)
			{
				num_count.push_back(i);
				//vector<int> res = count_height(pres_height)
			}
		}
		if(num_count.size() > 1)
		{
			for(int i=1;i<num_count.size();i++)
			{
				vector<int> res = count_height(pres_height, trie[pres_node].next[num_count.at(i)], trie);
				//result.emplace_back(res.begin(), res.end());
				for(int j=0;j<res.size();j++)
				{
					result.push_back(res[j]);
				}
			}
		}
		pres_height = trie[pres_node].next[num_count.at(0)];
	}
}*/

void count_height(const int text_size, int pres_node,vector<int>& result, const vector<int>& height,const vector<Node>& trie)
{
	if(trie[pres_node].isLeaf())
	{	
		result.push_back(text_size - height[pres_node]);
		return;
	}
	
	for(int i=0;i<5;i++)
	{
		if(trie[pres_node].next[i] != NA)
		{
			count_height(text_size, trie[pres_node].next[i], result, height, trie);
		}
	}
	
}

vector<int> solve (string& text, const vector <string>& patterns)
{
	text = text + "$";
	vector<int> result;
	int counter = 0;
	
	vector<int> height;
	vector<Node> trie;
	Node root;
	trie.push_back(root);
	counter++;
	height.push_back(NA);
	height[0] = 0;
	
	for(int i=0;i<text.size();i++)
	{
		string pres_substr = text.substr(i, text.size());
		int pres_node = 0;
		int height_counter = 1;
		for(int j=0;j<pres_substr.size();j++)
		{
			int letter_index = letterToIndex(pres_substr[j]);
			if(trie[pres_node].next[letter_index] == NA) // if the letter isn't found
			{
				trie[pres_node].next[letter_index] = counter;
				Node temp_node;
				trie.push_back(temp_node);
				height.push_back(height[pres_node] + 1);
				//height_counter++;
				pres_node = counter;
				counter++;
			}
			else // the letter is already stored
			{
				if(!trie[pres_node].isLeaf())
				{
					pres_node = trie[pres_node].next[letter_index];
				}
			}
		}
	}
	
	for(int i=0;i<patterns.size();i++)
	{
		int pres_node = 0;
		bool match = true;
		for(int j=0;j<patterns[i].size();j++)
		{
			int letter_index = letterToIndex(patterns[i][j]);
			if(trie[pres_node].next[letter_index] != NA)
			{
				pres_node = trie[pres_node].next[letter_index];
				//height_counter++;
			}
			else
			{
				match = false;
				break;
			}
		}
		
		if(match)
		{
			count_height(text.size(), pres_node, result, height, trie);
		}
	}
	
	return result;
}

int main()
{
	string t;

	cin >> t;

	int n;
	cin >> n;

	vector <string> patterns (n);
	for (int i = 0; i < n; i++)
	{
		cin >> patterns[i];
	}

	vector <int> ans;
	ans = solve (t, patterns);
	sort(ans.begin(), ans.end(), less<int>());
	//cout<<"exited!"<<endl;
	for (int i = 0; i < ans.size (); i++)
	{
		cout << ans[i];
		if (i + 1 < ans.size ())
		{
			cout << " ";
		}
		else
		{
			cout << endl;
		}
	}

	return 0;
}
