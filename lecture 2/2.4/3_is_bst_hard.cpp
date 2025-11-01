#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/resource.h>
#endif

using std::string;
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

void comp_progress(bool& status, const int& index, const int& start,const int& end, const vector<Node>& tree, const string& sub)
{
	if(index == -1)
	{
		return;
	}
	
	if(tree[index].key < start || tree[index].key > end)
	{
		status = false;
		return;
	}
	
	if(tree[index].left != -1 && tree[tree[index].left].key == tree[index].key)
	{
		status = false;
		return;
	}
	comp_progress(status, tree[index].left, start, tree[index].key, tree, "left");
	comp_progress(status, tree[index].right, tree[index].key, end, tree, "right");
	
	//std::cout<<"key: "<<tree[index].key<<" start: "<<start<<" end: "<<end<<" sub: "<<sub<<" status: "<<status<<endl;
	
	
	/*if(sub == "left" && tree[index].right != -1)
	{
		if(tree[tree[index].left].key == tree[index].key)
		{
			status = false;
			return;
		}
	}*/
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
  
  comp_progress(status, 0, min, max, tree, "left");
  
  return status;
}

int main_with_large_stack_space() {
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
  if (IsBinarySearchTree(tree))   {
    cout << "CORRECT" << endl;
  } else {
    cout << "INCORRECT" << endl;
  }
  return 0;
}

int main (int argc, char **argv)
{
#if defined(__unix__) || defined(__APPLE__)
  // Allow larger stack space
  const rlim_t kStackSize = 16 * 1024 * 1024;   // min stack size = 16 MB
  struct rlimit rl;
  int result;

  result = getrlimit(RLIMIT_STACK, &rl);
  if (result == 0)
  {
      if (rl.rlim_cur < kStackSize)
      {
          rl.rlim_cur = kStackSize;
          result = setrlimit(RLIMIT_STACK, &rl);
          if (result != 0)
          {
              std::cerr << "setrlimit returned result = " << result << std::endl;
          }
      }
  }
#endif

  return main_with_large_stack_space();
}

