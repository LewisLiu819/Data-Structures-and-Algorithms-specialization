#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

int const Letters =    4;
int const NA      =   -1;

struct Node
{
	int next[Letters];

	Node()
	{
		fill (next, next + Letters, NA);
	}

	bool isLeaf() const
	{
	    return (next[0] == NA && next[1] == NA && next[2] == NA && next[3] == NA);
	}
};

int letterToIndex(char letter)
{
	switch (letter)
	{
		case 'A': return 0; break;
		case 'C': return 1; break;
		case 'G': return 2; break;
		case 'T': return 3; break;
		default: assert (false); return -1;
	}
}

vector<int> solve (const string& text, int n, const vector <string>& patterns)
{
	vector<int> result;
	vector<Node> trie;
	unordered_map<string, int> height;
	Node root;
	trie.push_back(root);
	int size = 0;
	//buildTrie
	
	for(int i=0;i<patterns.size();i++)
	{
		Node* current = &root;
		
		for(int j=0;j<patterns[i].size();j++)
		{
			int index = letterToIndex(patterns[i].at(j));
			
			if(current->next[index] == NA)
			{
				current->next[index] = ++size;
				Node new_node;
				trie.push_back(new_node);
				current = &trie.back();
			}
			else
			{
				current = &trie[current->next[index]];
			}
		}
	}
	
	for(int i=0;i<text.size();i++)
	{
		//string sub_str = text.substr(i, text.size()-i);
		//cout<<sub_str<<endl;
		Node* current = &root;
		bool match = true;
		//for(int j=0;j<sub_str.size();j++)
		int j=i;
		//while(!current->isLeaf() && j<sub_str.size())
		while(!current->isLeaf() && j<text.size())
		{
			int index = letterToIndex(text[j]);
			j++;
			
			if(current->next[index] == NA)
			{
				match = false;
				break;
			}
			
			current = &trie[current->next[index]];
		}
		
		if(match && !(!current->isLeaf() && j == text.size()))
		{
			result.push_back(i);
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
	ans = solve (t, n, patterns);

	for (int i = 0; i < (int) ans.size (); i++)
	{
		cout << ans[i];
		if (i + 1 < (int) ans.size ())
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
