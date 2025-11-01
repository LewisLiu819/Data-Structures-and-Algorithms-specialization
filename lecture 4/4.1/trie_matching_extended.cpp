#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int const Letters = 4;
int const NA = -1;

struct Node
{
	int next[Letters];
	bool patternEnd;

	Node()
	{
		fill (next, next + Letters, NA);
		patternEnd = false;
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
		default: assert (false); return -1;
	}
}

vector<int> solve (string text, int n, vector <string> patterns)
{
	vector<int> result;
	vector<Node> trie;
	Node root;
	trie.push_back(root);
	int size = 0;
	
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
		current->patternEnd = true;
	}
	
	/*for(int i=0;i<trie.size();i++)
	{
		cout<<"i: "<<i<<"  ";
		for(int j=0;j<Letters;j++)
		{
			cout<<trie[i].next[j]<<' ';
		}
		cout<<endl;
	}*/
	
	for(int i=0;i<text.size();i++)
	{
		Node* current = &root;
		bool match = true;
		int j=i;
		//cout<<"i: "<<i<<" pattern_end: "<<!current->patternEnd<<" j<text.size():"<<(j<text.size())<<endl;
		while(!current->patternEnd && j<text.size())
		{
			int index = letterToIndex(text[j]);
			j++;
			
			if(current->next[index] == NA)
			{
				match = false;
				//cout<<"break"<<endl;
				break;
			}
			
			current = &trie[current->next[index]];
		}
		if(match && !(!current->patternEnd && j == text.size()))
		{
			result.push_back(i);
		}
	}
	// write your code here

	return result;
}

int main()
{
	string t;
	cin >> t;

	int n;
	cin >> n;

	vector<string> patterns (n);
	for (int i = 0; i < n; i++)
	{
		cin >> patterns[i];
	}

	vector<int> ans;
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
