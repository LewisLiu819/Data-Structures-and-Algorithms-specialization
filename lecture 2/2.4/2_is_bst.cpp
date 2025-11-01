#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

size_t INF = 0x3f3f3f3f;

struct Node {
  int key;
  int left;
  int right;

  Node() : key(0), left(-1), right(-1) {}
  Node(int key_, int left_, int right_) : key(key_), left(left_), right(right_) {}
};

void compare_progress(bool& status, int index, int start, int end, const vector<Node>& tree)
{
	if(index == -1)
	{
		return;
	}
	//std::cout<<"key: "<<tree[index].key<<" start: "<<start<<" end: "<<end<<endl;
	if(start > tree[index].key || tree[index].key > end)
	{
		status = false;
		//std::cout<<"status: "<<status<<endl;
		return;
	}
	
	compare_progress(status, tree[index].left, start, tree[index].key, tree);
	compare_progress(status, tree[index].right, tree[index].key, end, tree);
}

bool IsBinarySearchTree(const vector<Node>& tree) {
  bool status = true;
  
  int min = INF, max = -INF;
  for(int i=0;i<tree.size();i++)
  {
  	if(tree[i].key < min)
  	{
  		min = tree[i].key;
	}
	
	if(tree[i].key > max)
	{
		max = tree[i].key;
	} 
  }
  
  compare_progress(status, 0, min, max, tree);
  
  return status;
}

int main() {
  int nodes;
  cin >> nodes;
  vector<Node> tree;
  for (int i = 0; i < nodes; ++i) {
    int key, left, right;
    cin >> key >> left >> right;
    tree.push_back(Node(key, left, right));
  }
  if(tree.size() == 1 || tree.size() == 0)
  {
  	cout << "CORRECT" << endl;
  	return 0;
  }
  if (IsBinarySearchTree(tree))
  {
    cout << "CORRECT" << endl;
  } else {
    cout << "INCORRECT" << endl;
  }
  return 0;
}
