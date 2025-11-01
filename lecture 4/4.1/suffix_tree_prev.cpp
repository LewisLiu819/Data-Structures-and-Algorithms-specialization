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

const int letter_num = 5;
const int NA = -1;


int letter_to_index(char letter)
{
	//cout<<letter<<endl;
	switch(letter)
	{
		case 'A':{
			return 0;
			break;
		}
		case 'C':{
			return 1;
			break;
		}
		case 'G':{
			return 2;
			break;
		}
		case 'T':{
			return 3;
			break;
		}
		case '$':{
			return 4;
			break;
		}
		default :{
			assert(0);
			break;
		}
	}
}

char index_to_letter(int index)
{
	//cout<<letter<<endl;
	switch(index)
	{
		case 0:{
			return 'A';
			break;
		}
		case 1:{
			return 'C';
			break;
		}
		case 2:{
			return 'G';
			break;
		}
		case 3:{
			return 'T';
			break;
		}
		case 4:{
			return '$';
			break;
		}
		default :{
			cout<<"index: "<<index<<endl;
			assert(0);
			break;
		}
	}
}
struct Node
{
	int next[letter_num];
	
	Node()
	{
		for(int i=0;i<letter_num;i++)
		{
			next[i] = NA;
		}
	}
};

class suffix_trie
{
	private:
		Node root;
		vector<Node> trie;
	public:
		suffix_trie()
		{
			trie.push_back(root);
		}
		
		void construct(const string& text)
		{
			for(int i=0;i<text.size();i++)
			{
				Node* current = &trie[0];
				string substr = text.substr(i, text.size()-i);
				//cout<<substr<<endl;
				for(int j=0;j<substr.size();j++)
				{
					int index = letter_to_index(substr[j]);
					
					if(current->next[index] == NA)
					{
						current->next[index] = trie.size();
						trie.push_back(Node());
						current = &trie.back();
					}
					else
					{
						current = &trie[current->next[index]];
					}
				}
			}
		}
		
		vector<Node> get_trie()
		{
			return trie;
		}
};
/*std::pair<int, int> count_child(const Node*& node)
{
	int result = 0;
	int index = -1;
	for(int i=0;i<letter_num;i++)
	{
		if(node.next[i] != NA)
		{
			result++;
			index = i;
		}
	}
	
	return std::make_pair(result, index);
}

void compress(const string& text, Node*& pres_node, vector<Node> trie, string& str)
{
	std::pair<int,int> child = count_child(*pres_node);
	for(int i=0;i<letters;i++)
	{
		if(child.first == 1)
		{
			
		}
	}
}*/

/*void compress(const vector<Node>& trie, string& str, vector<string>& result, int pres_node){
	int counter;
	for(int i=0;i<5;i++)
	{
		if(trie[pres_node].next[i] != NA)
		{
			counter++;
		}
	}
	
	for(int i=0;i<5;i++)
	{
		if(trie[pres_node].next[i] != NA)
		{
			if(counter > 1)
			{
				result.push_back(str);
				str.clear();
			}
			str.push_back(index_to_letter(i));
			compress(trie, str, result, trie[pres_node].next[i]);
		}
	}
}*/

void compress(const vector<Node>& trie, string str, vector<string>& result, int pres_node)
{
	int counter = 0;
	int index = -1;
	for(int i=0;i<5;i++)
	{
		if(trie[pres_node].next[i] != NA)
		{
			counter++;
			index = i;
		}
	}
	
	if(counter > 1)
	{
		result.push_back(str);
		str.clear();
	}
	for(int i=0;i<5;i++)
	{
		if(trie[pres_node].next[i] != NA)
		{
			str.push_back(index_to_letter(i));
			compress(trie, str, result, trie[pres_node].next[i]);
			str.pop_back();
		}
	}
}

vector<string> ComputeSuffixTreeEdges(const string& text) {
  vector<string> result;
  suffix_trie t;
  t.construct(text);
  vector<Node> trie = t.get_trie();
  
  
  string str;
  compress(trie, str, result, 0);
  /*for(int i=0;i<trie.size();i++)
  {
  	int count = 0;
  	int index = -1;
	for(int j=0;j<letter_num;j++)
	{
		if(trie[i].next[j] != NA)
		{
			count++;
			index = j;
		}
	}
	cout<<"I: "<<i<<"  "<<count<<endl;
  	if(count == 1)
  	{
  		str = str + index_to_letter(index);
	}
  }*/
  
  return result;
}

int main() {
  string text;
  cin >> text;
  text+='$';
  vector<string> edges = ComputeSuffixTreeEdges(text);
  for (int i = 0; i < edges.size(); ++i) {
    cout << edges[i] << endl;
  }
  return 0;
}
